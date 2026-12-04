#pragma once

#include <windows.h>
#include <vector>

class ModbusRTU
{
public:
	ModbusRTU();
	~ModbusRTU();

	bool OpenPort(const std::string& portName, DWORD baudRate = 9600, BYTE parity = NOPARITY, BYTE byteSize = 8, BYTE stopBits = ONESTOPBIT);
	void ClosePort();
	bool IsOpen() const;

	bool ReadHoldingRegisters(uint8_t slaveId, uint16_t startAddr, uint16_t numRegs, std::vector<uint16_t>& values);
	bool WriteMultipleRegisters(uint8_t slaveId, uint16_t startAddr, const std::vector<uint16_t>& values);
	bool WriteSingleRegister(uint8_t slaveId, uint16_t registerAddr, uint16_t value);

private:
	ModbusRTU(const ModbusRTU&) = delete;
	ModbusRTU& operator = (const ModbusRTU&) = delete;

private:
	CRITICAL_SECTION cs_;
	HANDLE hCom_;
	bool isOpen_;

	bool SendRequest(const uint8_t* request, size_t len);
	bool ReceiveResponse(uint8_t* buffer, size_t expectedLen);
	bool CheckResponseCrc(const uint8_t* response, size_t len);

	static uint16_t CalculateCRC(const uint8_t* data, size_t length);
	std::vector<uint8_t> BuildRTUFrame(uint8_t slaveId, uint8_t functionCode, const std::vector<uint8_t>& data); // FIXIT: Not used

	bool ValidateResponse(const std::vector<uint8_t>& response, uint8_t expectedSlaveId, uint8_t expectedFunctionCode);
	void ModbusErrorMessage(size_t errorNumber, uint8_t slaveId, uint8_t functionCode, uint16_t startAddr, size_t length);

	std::vector<uint8_t> lastSentRequest_;  // последний успешно отправленный запрос

public:
	size_t modbusErrorNumber = 0;

	const int MaxHRGet = 125;
	const int MaxHRPut = 123;
	const int MaxHRAddr = 65535;

	static const uint8_t FuncReadHoldingRegisters = 0x03;
	static const uint8_t FuncWriteSingleRegister = 0x06;
	static const uint8_t FuncWriteMultipleRegisters = 0x10;

	const size_t HeaderLength = 4; // Minimal ADU length (uid+fid+CRC)
	const size_t AduAddressIndex = 0;
	const size_t AduFunctionIndex = 1;
	const size_t AduDataLengthIndex = 2;
	const size_t AduDataLoIndex = 3;
	const size_t AduDataHiIndex = 4;

	const size_t ReadIntervalTimeout = MAXDWORD;
	const size_t ReadTotalTimeoutConstant = 0;
	const size_t ReadTotalTimeoutMultiplier = 0;
	const size_t WriteTotalTimeoutConstant = 0;
	const size_t WriteTotalTimeoutMultiplier = 0;

	static const size_t ExceptionCodeIndex = 2;
	static const size_t ExceptionIllFunc = 1; // ?
	static const size_t ExceptionIllAddr = 2; // !
	static const size_t ExceptionIllValue = 3; // !!
	static const size_t ExceptionBitMask = 0x7F;

	static const size_t ModbusErrILLFUN = 1; // MODBUS error code: ILLEGAL FUNCTION
	static const size_t ModbusErrILLADR = 2; // MODBUS error code: ILLEGAL DATA ADDRESS
	static const size_t ModbusErrILLVAL = 3; // MODBUS error code: ILLEGAL DATA VALUE

	// Additional constants
	static const size_t ModbusErrBADLEN = 256; // MODBUS error code: ADU/PDU length is not looks valid
	static const size_t ModbusErrBADCRC = 257; // MODBUS error code: CRC/LRC checksum is not valid
	static const size_t ModbusErrBADUID = 258; // MODBUS error code: Unit ID is not valid
	static const size_t ModbusErrBADCMD = 259; // MODBUS error code: Bad command id
};
