#pragma once

#include <vector>

class Utils
{
public:
	static void ValidateNumber(int& number, const int* max)
	{
		number > * max ? number = *max : number;
		number < 0 ? number = 1 : number;
		number > 0 ? number-- : number;
	}

	static void ValidateNumber(int& number, const size_t max)
	{
		number > max ? number = max : number;
		number < 0 ? number = 1 : number;
		number > 0 ? number-- : number;
	}
};

/// <summary>
///
/// </summary>
class Device
{
private:
	int Address;
	int State;

public:
	Device() : Address(0), State(0) {}

	void SetAddress(int address);
	int const GetAddress();

	void SetState(int state);
	int const GetState();
};

class Valve : private Device
{
public:
	using Device::SetAddress;
	using Device::GetAddress;
	using Device::SetState;
	using Device::GetState;
};

class Pump : private Device
{
public:
	using Device::SetAddress;
	using Device::GetAddress;
	using Device::SetState;
	using Device::GetState;
};

class Actuator
{
private:
	std::vector<Valve> valves;
	std::vector<Pump> pumps;

public:
	Actuator(int maxValves, int maxPumps) : valves(maxValves), pumps(maxPumps) {}

	void SetValveAddress(int valveNumber, int valveAddress);
	int GetValveAddress(int valveNumber);

	void SetValveState(int valveNumber, int valveState);
	int GetValveState(int valveNumber);

	void SetPumpAddress(int pumpNumber, int pumpAddress);
	int GetPumpAddress(int pumpNumber);

	void SetPumpState(int pumpNumber, int pumpState);
	int GetPumpState(int pumpNumber);
};

/// <summary>
/// BUA unit data class
/// </summary>
class BuaData : public Actuator
{
private:
	float pressure1_;
	float pressure2_;
	float conduct_;
	int conductHi_;
	int conductLo_;
	int coordX_;
	int coordY_;
	int coordZ_;
	int tank1Status_;
	int tank2Status_;

public:
	void SetConductHi(int hi) { conductHi_ = hi; }
	void SetConductLo(int lo) { conductLo_ = lo; }
	int GetConductHi() { return conductHi_; }
	int GetConductLo() { return conductLo_; }

	void SetConduct(float cond) { conduct_ = cond; }
	float GetConduct() { return conduct_; }

	void SetPressure(int num, float press);
	float GetPressure1() const { return pressure1_; }
	float GetPressure2() const { return pressure2_; }

	void SetCoord(int num, int coord);
	int GetCoordX() const { return coordX_; }
	int GetCoordY() const { return coordY_; }
	int GetCoordZ() const { return coordZ_; }

	void SetTankStatus(int number, int status);
	int GetTankStatus(int number);

private:
	void SetPressure1(float press) { pressure1_ = press; }
	void SetPressure2(float press) { pressure2_ = press; }

	void SetCoordX(int x) { coordX_ = x; }
	void SetCoordY(int y) { coordY_ = y; }
	void SetCoordZ(int z) { coordZ_ = z; }

public:
	static const int ModuleAddress = 71;
	static const int MaxValves = 4;
	static const int MaxPumps = 5;

	static const int Valve1 = 1;
	static const int Valve2 = 2;
	static const int Valve3 = 3;
	static const int Valve4 = 4;

	static const int Pump1 = 1;
	static const int Pump2 = 2;
	static const int Pump3 = 3;
	static const int Pump4 = 4;
	static const int Pump5 = 5;

	static inline int MakeWaterState = 0;
	static inline int SprinkleTank = 0;

	static const int TankStatusFilling = 1;
	static const int TankStatusSprinkle = 2;
	static const int TankStatusDischarge = 3;

public:
	BuaData() : Actuator(MaxValves, MaxPumps) {}

	using Actuator::SetValveAddress;
	using Actuator::GetValveAddress;
	using Actuator::SetValveState;
	using Actuator::GetValveState;

	using Actuator::SetPumpAddress;
	using Actuator::GetPumpAddress;
	using Actuator::SetPumpState;
	using Actuator::GetPumpState;
};

///
/// Light and ventilation unit data
/// 
class LightData
{
public:
	LightData();

private:
	float photoperiod_;
	int whiteLightPower_;
	int redLightPower_;
	int fanPower_;
	//std::vector<bool> platesEnabled;
	//std::vector<int> platesValues;
	std::vector<bool> redEnabled; // FIXIT: Пока не работает как надо!!!
	std::vector<int> redValues; // FIXIT: Пока не работает как надо!!!
	std::vector<bool> whiteEnabled; // FIXIT: Пока не работает как надо!!!
	std::vector<int> whiteValues; // FIXIT: Пока не работает как надо!!!
	std::vector<bool> fanEnabled; // FIXIT: Пока не работает как надо!!!
	std::vector<int> fanValues; // FIXIT: Пока не работает как надо!!!

public:
	void SetPhotoperiod(float photoperiod);
	float GetPhotoperiod();
	void SetWhiteLightPower(int power);
	void SetRedLightPower(int power);
	void SetFanPower(int power);
	int GetWhiteLightPower();
	int GetRedLightPower();
	int GetFanPower();
	void SetRedEnabledFlags(int index, bool flag); // FIXIT: Пока не работает как надо!!!
	bool IsRedEnabledFlag(int index); // FIXIT: Пока не работает как надо!!!

public:
	static const int LightMinAddress = 1;
	static const int LightMaxAddress = 12;

	static const int LightPanel1Address = 1;
	static const int LightPanel2Address = 2;
	static const int LightPanel3Address = 3;
	static const int LightPanel4Address = 4;
	static const int LightPanel5Address = 5;
	static const int LightPanel6Address = 6;

	static const int EditDisable = 0;
	static const int EditEnable = 1;

	static int sWhiteEnabled;
	static int sRedEnabled;
	static int sFanEnabled;

	static int sWhiteEditFlag;
	static int sRedEditFlag;
	static int sFanEditFlag;
};

/// <summary>
/// Roots unit data
/// </summary>
class RootsData : public Actuator
{
private:
	float pressure1_;
	float pressure2_;
	float pressure3_;
	float pressure4_;
	float pressure5_;
	float pressure6_;
	float rotateAngle1_;
	float rotateAngle2_;
	long long flowRateMs1_ = 0;
	long long flowRateMs2_ = 0;
	long long flowRateMs3_ = 0;
	long long flowRateMs4_ = 0;
	long long flowRateMs5_ = 0;
	long long flowRateMs6_ = 0;
	System::TimeSpan flowRateTime1_;
	System::TimeSpan flowRateTime2_;
	System::TimeSpan flowRateTime3_;
	System::TimeSpan flowRateTime4_;
	System::TimeSpan flowRateTime5_;
	System::TimeSpan flowRateTime6_;
	bool root1Enable_ = false; // TODO: Реализовать через массив
	bool root2Enable_ = false;
	bool root3Enable_ = false;
	bool root4Enable_ = false;
	bool root5Enable_ = false;
	bool root6Enable_ = false;

public:
	void SetPressure(int num, float press);
	void SetRotateAngle(int num, float angle);
	float GetAngle() const { return rotateAngle1_; };
	float GetPressure(int number) const;
	float GetRootAngleA(int number) const;
	float GetRootAngleB(int number) const;
	float GetRootPressHi(int number) const;
	float GetRootPressLo(int number) const;

	void SetFlowRateMs(int number, long long rate);
	long long GetFlowRateMs(int number) const;
	void SetFlowRateTime(int number, System::TimeSpan time);
	System::TimeSpan GetFlowRateTime(int number) const;

	void SetRootEnable(int number, bool state);
	bool GetRootEnable(int number);

	float GetPressure1() const { return pressure1_; }  // FIXIT: Delete later...
	float GetPressure2() const { return pressure2_; }  // FIXIT: Delete later...
	float GetPressure3() const { return pressure3_; }  // FIXIT: Delete later...
	float GetPressure4() const { return pressure4_; }  // FIXIT: Delete later...
	float GetPressure5() const { return pressure5_; }  // FIXIT: Delete later...
	float GetPressure6() const { return pressure6_; }  // FIXIT: Delete later...
	float GetRotateAngle1() const { return rotateAngle1_; }	// FIXIT: Delete later...
	float GetRotateAngle2() const { return rotateAngle2_; }	// FIXIT: Delete later...

private:
	void SetPressure1(float press) { pressure1_ = press; }
	void SetPressure2(float press) { pressure2_ = press; }
	void SetPressure3(float press) { pressure3_ = press; }
	void SetPressure4(float press) { pressure4_ = press; }
	void SetPressure5(float press) { pressure5_ = press; }
	void SetPressure6(float press) { pressure6_ = press; }
	void SetRotateAngle1(float angle) { rotateAngle1_ = angle; }
	void SetRotateAngle2(float angle) { rotateAngle2_ = angle; }

public:
	static const int ModuleAddress = 72;
	static const int MaxValves = 6;
	static const int MaxPumps = 6;

	static const int Valve1 = 1;
	static const int Valve2 = 2;
	static const int Valve3 = 3;
	static const int Valve4 = 4;
	static const int Valve5 = 5;
	static const int Valve6 = 6;

	static const int Pump1 = 1;
	static const int Pump2 = 2;
	static const int Pump3 = 3;
	static const int Pump4 = 4;
	static const int Pump5 = 5;
	static const int Pump6 = 6;

	static const int Root1AngleA = 331;
	static const int Root1AngleB = 149;
	static const int Root2AngleA = 31;
	static const int Root2AngleB = 209;
	static const int Root3AngleA = 91;
	static const int Root3AngleB = 269;
	static const int Root4AngleA = 151;
	static const int Root4AngleB = 339;
	static const int Root5AngleA = 211;
	static const int Root5AngleB = 39;
	static const int Root6AngleA = 271;
	static const int Root6AngleB = 99;

private:
	const float DefaultPressHiThreshold = -0.7f;
	const float DefaultPressLoThreshold = -0.9f;

	const float Root1PressHiKPa = -0.9f;
	const float Root1PressLoKPa = -1.1f;
	const float Root2PressHiKPa = DefaultPressHiThreshold;
	const float Root2PressLoKPa = DefaultPressLoThreshold;
	const float Root3PressHiKPa = DefaultPressHiThreshold;
	const float Root3PressLoKPa = DefaultPressLoThreshold;
	const float Root4PressHiKPa = DefaultPressHiThreshold;
	const float Root4PressLoKPa = DefaultPressLoThreshold;
	const float Root5PressHiKPa = -0.9f;
	const float Root5PressLoKPa = -1.1f;
	const float Root6PressHiKPa = -0.9f;
	const float Root6PressLoKPa = -1.1f;

public:
	RootsData() : Actuator(MaxValves, MaxPumps) {}

	using Actuator::SetValveAddress;
	using Actuator::GetValveAddress;
	using Actuator::SetValveState;
	using Actuator::GetValveState;

	using Actuator::SetPumpAddress;
	using Actuator::GetPumpAddress;
	using Actuator::SetPumpState;
	using Actuator::GetPumpState;
};

class AirFilterData
{
private:
	float temperature_;
	float humidity_;
	int fanBlowerState_;

public:
	void SetData(int num, float value);
	float GetTemperature() const { return temperature_; }
	float GetHumidity() const { return humidity_; }
	int GetFanBlowerState() const { return fanBlowerState_; }

private:
	void SetTemperature(float press) { temperature_ = press; }
	void SetHumidity(float press) { humidity_ = press; }
	void SetFanBlowerState(int state) { fanBlowerState_ = state; }

public:
	static const int ModuleAddress = 73;
};

class MkVmData
{
private:
	float temperature_;
	float humidity_;

public:
	void SetData(int num, float value);
	float GetTemperature() const { return temperature_; }
	float GetHumidity() const { return humidity_; }

private:
	void SetTemperature(float press) { temperature_ = press; }
	void SetHumidity(float press) { humidity_ = press; }

public:
	static const int ModuleAddress = 74;
};
