#include <chrono>
#include <thread>

#include "Modbus.h"
#include "Utils.h"
#include "Logger.h"

using namespace std;

ModbusRTU::ModbusRTU() : hCom_(INVALID_HANDLE_VALUE), isOpen_(false)
{
	InitializeCriticalSection(&cs_);
}

ModbusRTU::~ModbusRTU()
{
	ClosePort();
	DeleteCriticalSection(&cs_);
}

bool ModbusRTU::OpenPort(const string& portName, DWORD baudRate, BYTE parity, BYTE byteSize, BYTE stopBits)
{
	ClosePort();

	std::wstring wPortName(portName.begin(), portName.end());
	wPortName = L"\\\\.\\" + wPortName;

	hCom_ = CreateFileW(wPortName.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hCom_ == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	DCB dcb = { 0 };
	dcb.DCBlength = sizeof(DCB);

	if (GetCommState(hCom_, &dcb) == false)
	{
		ShowLastError();
		Logger::Log("GetCommState fault!\n");
		ClosePort();
		return false;
	}

	dcb.BaudRate = baudRate;
	dcb.ByteSize = byteSize;
	dcb.StopBits = stopBits;
	dcb.Parity = parity;
	dcb.fBinary = TRUE; // ???
	dcb.fDtrControl = DTR_CONTROL_ENABLE;
	dcb.fRtsControl = RTS_CONTROL_ENABLE;
	dcb.fOutxCtsFlow = FALSE;
	dcb.fOutxDsrFlow = FALSE;
	dcb.fDsrSensitivity = FALSE;
	dcb.fTXContinueOnXoff = TRUE;
	dcb.fOutX = FALSE;
	dcb.fInX = FALSE;
	dcb.fErrorChar = FALSE;
	dcb.fNull = FALSE;
	dcb.fAbortOnError = FALSE;

	if (SetCommState(hCom_, &dcb) == false)
	{
		Logger::Log("SetCommState fault\n");
		ClosePort();
		return false;
	}

	COMMTIMEOUTS timeouts = { 0 };

	timeouts.ReadIntervalTimeout = ReadIntervalTimeout;
	timeouts.ReadTotalTimeoutConstant = ReadTotalTimeoutConstant;
	timeouts.ReadTotalTimeoutMultiplier = ReadTotalTimeoutMultiplier;
	timeouts.WriteTotalTimeoutConstant = WriteTotalTimeoutConstant;
	timeouts.WriteTotalTimeoutMultiplier = WriteTotalTimeoutMultiplier;

	if (SetCommTimeouts(hCom_, &timeouts) == false)
	{
		Logger::Log("SetCommTimeouts fault\n");
		ClosePort();
		return false;
	}

	PurgeComm(hCom_, PURGE_RXCLEAR | PURGE_TXCLEAR);
	isOpen_ = true;

	return true;
}

void ModbusRTU::ClosePort()
{
	if (hCom_ != INVALID_HANDLE_VALUE)
	{
		try
		{
			LeaveCriticalSection(&cs_);
			PurgeComm(hCom_, PURGE_RXCLEAR | PURGE_TXCLEAR);
			CloseHandle(hCom_);
			hCom_ = INVALID_HANDLE_VALUE;
			isOpen_ = false;
			Logger::Log("Port closed success...\n");
		}
		catch (...)
		{
			Logger::Log("Port closed failure!\n");
		}
	}
}


bool ModbusRTU::IsOpen() const
{
	return isOpen_;
}

static std::string ToHexString(const uint8_t* data, size_t len)
{
	static const char hex[] = "0123456789abcdef";
	std::string result;
	result.reserve(len * 2);

	for (size_t i = 0; i < len; ++i)
	{
		result += hex[data[i] >> 4];
		result += hex[data[i] & 0x0F];
	}

	return result;
}

bool ModbusRTU::SendRequest(const uint8_t* request, size_t len)
{
	if (!isOpen_)
		return false;

	PurgeComm(hCom_, PURGE_RXCLEAR);

	DWORD bytesWritten = 0;

	if (!WriteFile(hCom_, request, (DWORD)len, &bytesWritten, NULL) || bytesWritten != (DWORD)len)
	{
		Logger::Log("Modbus: WriteFile failed, GetLastError = " + std::to_string(GetLastError()));
		return false;
	}

	if (!FlushFileBuffers(hCom_))
	{
		Logger::Log("Modbus: FlushFileBuffers failed, GetLastError = " + std::to_string(GetLastError()));
		return false;
	}

	lastSentRequest_.assign(request, request + len);

	if (Logger::debugFlags == Logger::dfDetails)
		Logger::Log("COM >> " + ToHexString(request, len));

	return true;
}

bool ModbusRTU::ReceiveResponse(uint8_t* buffer, size_t expectedLen)
{
	if (!isOpen_ || buffer == nullptr || expectedLen == 0)
		return false;

	const auto StartTime = chrono::steady_clock::now();
	const auto Timeout = chrono::milliseconds(1000); // FIXIT: Magical number 1000? Сделать настраиваемым

	size_t total = 0;

	while (total < expectedLen)
	{
		DWORD bytesRead = 0;

		if (!ReadFile(hCom_, buffer + total, (DWORD)(expectedLen - total), &bytesRead, NULL))
		{
			const DWORD err = GetLastError();
			Logger::Log("Modbus: ReadFile failed, GetLastError = " + std::to_string(err));
			PurgeComm(hCom_, PURGE_RXCLEAR);
			return false;
		}

		total += bytesRead;

		if (total >= expectedLen)
			break;

		if (chrono::steady_clock::now() > StartTime + Timeout)
		{
			Logger::Log("Timeout detected on send message: " + ToHexString(lastSentRequest_.data(), lastSentRequest_.size()));
			PurgeComm(hCom_, PURGE_RXCLEAR);
			return false;
		}

		this_thread::sleep_for(chrono::milliseconds(5));
	}

	if (Logger::debugFlags == Logger::dfDetails)
	{
		Logger::Log("COM << " + ToHexString(lastSentRequest_.data(), lastSentRequest_.size()));
	}

	return true;
}

bool ModbusRTU::CheckResponseCrc(const uint8_t* response, size_t len)
{
	if (len < 2)
		return false;

	uint16_t receivedCRC = response[len - 2] | (response[len - 1] << 8);
	uint16_t calculatedCRC = CalculateCRC(response, len - 2);

	return receivedCRC == calculatedCRC;
}

bool ModbusRTU::ReadHoldingRegisters(uint8_t slaveId, uint16_t startAddr, uint16_t numRegs, std::vector<uint16_t>& values)
{
	TryEnterCriticalSection(&cs_);

	bool success = false;
	values.clear();

	try
	{
		if (!isOpen_)
		{
			Logger::Log("COM port closed!");
			return false;
		}

		std::vector<uint8_t> request(8);

		request[0] = slaveId;
		request[1] = FuncReadHoldingRegisters;
		request[2] = (startAddr >> 8) & 0xFF;
		request[3] = startAddr & 0xFF;
		request[4] = (numRegs >> 8) & 0xFF;
		request[5] = numRegs & 0xFF;

		uint16_t crc = CalculateCRC(request.data(), 6);

		request[6] = crc & 0xFF;
		request[7] = (crc >> 8) & 0xFF;

		if (!SendRequest(request.data(), 8))
		{
			request.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		size_t expectedLen = 5 + 2 * numRegs;
		std::vector<uint8_t> response(expectedLen);

		if (!ReceiveResponse(response.data(), expectedLen))
		{
			response.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		if (!ValidateResponse(response, slaveId, FuncReadHoldingRegisters))
		{
			if (Logger::debugFlags == Logger::dfDetails)
			{
				std::string s = "";

				for (int i = 0; i < response.size(); i++)
				{
					s += to_string(response[i]) + " ";
				}

				Logger::Log("Incorrect response (len = " + to_string(response.size()) + "): " + s + Logger::data);
			}

			response.clear();
			ModbusErrorMessage(modbusErrorNumber, slaveId, FuncReadHoldingRegisters, startAddr, expectedLen);
			PurgeComm(hCom_, PURGE_RXCLEAR);
			LeaveCriticalSection(&cs_);
			return false;
		}

		for (uint16_t i = 0; i < numRegs; ++i)
		{
			uint16_t val = (response[3 + 2 * i] << 8) | response[4 + 2 * i];
			values.push_back(val);
		}

		request.clear();
		response.clear();
		success = true;
	}
	catch (...)
	{
		Logger::Log("ReadHoldingRegisters EXCEPTION!");
		PurgeComm(hCom_, PURGE_RXCLEAR);
		success = false;
	}

	LeaveCriticalSection(&cs_);
	return success;
}

bool ModbusRTU::WriteSingleRegister(uint8_t slaveId, uint16_t registerAddr, uint16_t value)
{
	TryEnterCriticalSection(&cs_);

	bool success = false;

	try
	{
		if (!isOpen_)
		{
			Logger::Log("COM Port closed!");
			LeaveCriticalSection(&cs_);
			return false;
		}

		std::vector<uint8_t> request(8);

		request[0] = slaveId;
		request[1] = FuncWriteSingleRegister;
		request[2] = (registerAddr >> 8) & 0xFF;
		request[3] = registerAddr & 0xFF;
		request[4] = (value >> 8) & 0xFF;
		request[5] = value & 0xFF;

		uint16_t crc = CalculateCRC(request.data(), 6);

		request[6] = crc & 0xFF;
		request[7] = (crc >> 8) & 0xFF;

		if (!SendRequest(request.data(), 8))
		{
			request.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		std::vector<uint8_t> response(8);

		if (!ReceiveResponse(response.data(), 8))
		{
			response.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		if (!CheckResponseCrc(response.data(), 8))
		{
			response.clear();
			Logger::Log("Bad response CRC on write single register!");
			LeaveCriticalSection(&cs_);
			return false;
		}

		if (memcmp(request.data(), response.data(), 6) != 0)
		{
			request.clear();
			response.clear();
			Logger::Log("Bad response on write single register!");
			LeaveCriticalSection(&cs_);
			return false;
		}

		request.clear();
		response.clear();
		success = true;
	}
	catch (...)
	{
		Logger::Log("WriteSingleRegister EXCEPTION!");
		success = false;
	}

	LeaveCriticalSection(&cs_);
	return success;
}

bool ModbusRTU::WriteMultipleRegisters(uint8_t slaveId, uint16_t startAddr, const std::vector<uint16_t>& values)
{
	TryEnterCriticalSection(&cs_);

	bool success = false;

	try
	{
		if (!isOpen_)
		{
			Logger::Log("...PortClosed!");
			LeaveCriticalSection(&cs_);
			return false;
		}

		if (values.empty())
		{
			Logger::Log("...Empty data to write!");
			LeaveCriticalSection(&cs_);
			return false;
		}

		uint16_t numRegs = static_cast<uint16_t>(values.size());
		uint8_t byteCount = static_cast<uint8_t>(numRegs * 2);

		size_t requestLen = 6 + 1 + (2 * numRegs) + 2;
		std::vector<uint8_t> request(requestLen);

		request[0] = slaveId;
		request[1] = FuncWriteMultipleRegisters;
		request[2] = (startAddr >> 8) & 0xFF;
		request[3] = startAddr & 0xFF;
		request[4] = (numRegs >> 8) & 0xFF;
		request[5] = numRegs & 0xFF;
		request[6] = byteCount;

		for (uint16_t i = 0; i < numRegs; ++i)
		{
			request[7 + 2 * i] = (values[i] >> 8) & 0xFF;
			request[8 + 2 * i] = values[i] & 0xFF;
		}

		uint16_t crc = CalculateCRC(request.data(), requestLen - 2);

		request[requestLen - 2] = crc & 0xFF;
		request[requestLen - 1] = (crc >> 8) & 0xFF;

		if (!SendRequest(request.data(), requestLen))
		{
			request.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		const size_t expectedLen = 8;
		std::vector<uint8_t> response(8);

		if (!ReceiveResponse(response.data(), expectedLen))
		{
			response.clear();
			LeaveCriticalSection(&cs_);
			return false;
		}

		if (!ValidateResponse(response, slaveId, FuncWriteMultipleRegisters))
		{
			response.clear();
			ModbusErrorMessage(modbusErrorNumber, slaveId, FuncWriteMultipleRegisters, startAddr, expectedLen);
			PurgeComm(hCom_, PURGE_RXCLEAR);
			LeaveCriticalSection(&cs_);
			return false;
		}

		request.clear();
		response.clear();
		success = true;
	}
	catch (...)
	{
		Logger::Log("...WriteMultipleRegisters EXCEPTION!");
		PurgeComm(hCom_, PURGE_TXCLEAR);
		success = false;
	}

	LeaveCriticalSection(&cs_);
	return success;
}

uint16_t ModbusRTU::CalculateCRC(const uint8_t* data, size_t length)
{
	uint16_t crc = 0xFFFF;

	for (size_t i = 0; i < length; i++)
	{
		crc ^= (uint16_t)data[i];

		for (int j = 0; j < 8; j++)
		{
			if (crc & 0x0001)
			{
				crc >>= 1;
				crc ^= 0xA001;
			}
			else
			{
				crc >>= 1;
			}
		}
	}

	return crc;
}

vector<uint8_t> ModbusRTU::BuildRTUFrame(uint8_t slaveId, uint8_t functionCode, const vector<uint8_t>& data)
{
	vector<uint8_t> frame;
	frame.reserve(data.size() + 4);

	// Push: Addr + Func + Data + Crc
	frame.push_back(slaveId);
	frame.push_back(functionCode);
	frame.insert(frame.end(), data.begin(), data.end());

	uint16_t crc = CalculateCRC(frame.data(), frame.size());

	frame.push_back(crc & 0xFF); // lo byte
	frame.push_back((crc >> 8) & 0xFF); // hi byte

	return frame;
}

bool ModbusRTU::ValidateResponse(const vector<uint8_t>& response, uint8_t expectedSlaveId, uint8_t expectedFunctionCode)
{
	// Check response size
	if (response.size() < HeaderLength)
	{
		if (response.size() != 0)
		{
			modbusErrorNumber = ModbusErrBADLEN;
		}

		return false;
	}

	// Check CRC
	uint16_t receivedCRC = (response[response.size() - 1] << 8) | response[response.size() - 2];
	uint16_t calculatedCRC = CalculateCRC(response.data(), response.size() - 2);

	if (receivedCRC != calculatedCRC)
	{
		if (Logger::debugFlags == Logger::dfDetails)
			Logger::data = " [rec crc = " + to_string(receivedCRC) + " calc crc = " + to_string(calculatedCRC) + "]";

		modbusErrorNumber = ModbusErrBADCRC;
		return false;
	}

	// Check device address
	if (response[AduAddressIndex] != expectedSlaveId)
	{
		modbusErrorNumber = ModbusErrBADUID;
		return false;
	}

	// Check function code
	if (response[AduFunctionIndex] != expectedFunctionCode)
	{
		if ((response[AduFunctionIndex] & ExceptionBitMask) != expectedFunctionCode)
		{
			switch (response[ExceptionCodeIndex])
			{
			case ExceptionIllFunc:
				modbusErrorNumber = ModbusErrILLFUN;
				break;
			case ExceptionIllAddr:
				modbusErrorNumber = ModbusErrILLADR;
				break;
			case ExceptionIllValue:
				modbusErrorNumber = ModbusErrILLVAL;
				break;
			default:
				Logger::Log("Modbus error code: " + (int)response[ExceptionCodeIndex]);
				break;
			}

			return false;
		}
	}

	return true;
}

void ModbusRTU::ModbusErrorMessage(size_t errorNumber, uint8_t slaveId, uint8_t functionCode, uint16_t startAddr, size_t length)
{
	string errInfo = " | adr " + to_string(slaveId) + " | fun " + to_string(functionCode) +
		" | reg " + to_string(startAddr) + " | len " + to_string(length);

	switch (errorNumber)
	{
	case ModbusErrILLFUN:
		Logger::Log("Illegal function (err " + to_string(ModbusErrILLFUN) + errInfo + ")");
		break;
	case ModbusErrILLADR:
		Logger::Log("Illegal address (err " + to_string(ModbusErrILLADR) + errInfo + ")");
		break;
	case ModbusErrILLVAL:
		Logger::Log("Illegal value (err " + to_string(ModbusErrILLVAL) + errInfo + ")");
		break;
	case ModbusErrBADLEN:
		Logger::Log("Bad length (err " + to_string(ModbusErrBADLEN) + errInfo + ")");
		break;
	case ModbusErrBADCRC:
		Logger::Log("Bad CRC (err " + to_string(ModbusErrBADCRC) + errInfo + ")");
		break;
	case ModbusErrBADUID:
		Logger::Log("Bad UnitId (err " + to_string(ModbusErrBADUID) + errInfo + ")");
		break;
	default:
		break;
	}
}
