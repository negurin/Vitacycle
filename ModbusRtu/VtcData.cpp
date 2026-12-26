#include "VtcData.h"

/////////////////////////
/// Device implementation
/////////////////////////
void Device::SetAddress(int address)
{
    Address = address;
}

int const Device::GetAddress()
{
    return Address;
}

void Device::SetState(int state)
{
    State = state;
}

int const Device::GetState()
{
    return State;
}

///////////////////////////
/// Actuator implementation
///////////////////////////
void Actuator::SetValveAddress(int valveNumber, int valveAddress)
{
    Utils::ValidateNumber(valveNumber, valves.size());
    valves[valveNumber].SetAddress(valveAddress);
}

int Actuator::GetValveAddress(int valveNumber)
{
    Utils::ValidateNumber(valveNumber, valves.size());
    return valves[valveNumber].GetAddress();
}

void Actuator::SetValveState(int valveNumber, int valveState)
{
    Utils::ValidateNumber(valveNumber, valves.size());
    valves[valveNumber].SetState(valveState);
}

int Actuator::GetValveState(int valveNumber)
{
    Utils::ValidateNumber(valveNumber, valves.size());
    return valves[valveNumber].GetState();
}

void Actuator::SetPumpAddress(int pumpNumber, int pumpAddress)
{
    Utils::ValidateNumber(pumpNumber, pumps.size());
    pumps[pumpNumber].SetAddress(pumpAddress);
}

int Actuator::GetPumpAddress(int pumpNumber)
{
    Utils::ValidateNumber(pumpNumber, pumps.size());
    return pumps[pumpNumber].GetAddress();
}

void Actuator::SetPumpState(int pumpNumber, int pumpState)
{
    Utils::ValidateNumber(pumpNumber, pumps.size());
    pumps[pumpNumber].SetState(pumpState);
}

int Actuator::GetPumpState(int pumpNumber)
{
    Utils::ValidateNumber(pumpNumber, pumps.size());
    return pumps[pumpNumber].GetState();
}

//////////////
/// Light Data
//////////////
int LightData::sWhiteEnabled = 0;
int LightData::sRedEnabled = 0;
int LightData::sFanEnabled = 0;

int LightData::sWhiteEditFlag = 0;
int LightData::sRedEditFlag = 0;
int LightData::sFanEditFlag = 0;

/////////////
/// ROOT Data
/////////////
void RootsData::SetPressure(int num, float press)
{
    switch (num)
    {
    case (1): SetPressure1(press); break;
    case (2): SetPressure2(press); break;
    case (3): SetPressure3(press); break;
    case (4): SetPressure4(press); break;
    case (5): SetPressure5(press); break;
    case (6): SetPressure6(press); break;
    default: break;
    }
}

void RootsData::SetRotateAngle(int num, float angle)
{
    switch (num)
    {
    case (1): SetRotateAngle1(angle); break;
    case (2): SetRotateAngle2(angle); break;
    default: break;
    }
}

float RootsData::GetPressure(int number) const
{
    switch (number)
    {
    case (1): return pressure1_; break;
    case (2): return pressure2_; break;
    case (3): return pressure3_; break;
    case (4): return pressure4_; break;
    case (5): return pressure5_; break;
    case (6): return pressure6_; break;
    default: return 0.0f; break;
    }
}

float RootsData::GetRootAngleA(int number) const
{
    switch (number)
    {
    case (1): return Root1AngleA; break;
    case (2): return Root2AngleA; break;
    case (3): return Root3AngleA; break;
    case (4): return Root4AngleA; break;
    case (5): return Root5AngleA; break;
    case (6): return Root6AngleA; break;
    default: return 0.0f; break;
    }
}

float RootsData::GetRootAngleB(int number) const
{
    switch (number)
    {
    case (1): return Root1AngleB; break;
    case (2): return Root2AngleB; break;
    case (3): return Root3AngleB; break;
    case (4): return Root4AngleB; break;
    case (5): return Root5AngleB; break;
    case (6): return Root6AngleB; break;
    default: return 0.0f; break;
    }
}

float RootsData::GetRootPressHi(int number) const
{
    switch (number)
    {
    case (1): return Root1PressHiKPa; break;
    case (2): return Root2PressHiKPa; break;
    case (3): return Root3PressHiKPa; break;
    case (4): return Root4PressHiKPa; break;
    case (5): return Root5PressHiKPa; break;
    case (6): return Root6PressHiKPa; break;
    default: return DefaultPressHiThreshold; break;
    }
}

float RootsData::GetRootPressLo(int number) const
{
    switch (number)
    {
    case (1): return Root1PressLoKPa; break;
    case (2): return Root2PressLoKPa; break;
    case (3): return Root3PressLoKPa; break;
    case (4): return Root4PressLoKPa; break;
    case (5): return Root5PressLoKPa; break;
    case (6): return Root6PressLoKPa; break;
    default: return DefaultPressLoThreshold; break;
    }
}

void RootsData::SetFlowRateMs(int number, long long rate)
{
    switch (number)
    {
    case (1): flowRateMs1_ = rate; break;
    case (2): flowRateMs2_ = rate; break;
    case (3): flowRateMs3_ = rate; break;
    case (4): flowRateMs4_ = rate; break;
    case (5): flowRateMs5_ = rate; break;
    case (6): flowRateMs6_ = rate; break;
    default: break;
    }
}

long long RootsData::GetFlowRateMs(int number) const
{
    switch (number)
    {
    case (1): return flowRateMs1_;
    case (2): return flowRateMs2_;
    case (3): return flowRateMs3_;
    case (4): return flowRateMs4_;
    case (5): return flowRateMs5_;
    case (6): return flowRateMs6_;
    default: return -1;
    }
}

void RootsData::SetFlowRateTime(int number, System::TimeSpan time)
{
    switch (number)
    {
    case (1): flowRateTime1_ = time; break;
    case (2): flowRateTime2_ = time; break;
    case (3): flowRateTime3_ = time; break;
    case (4): flowRateTime4_ = time; break;
    case (5): flowRateTime5_ = time; break;
    case (6): flowRateTime6_ = time; break;
    default: break;
    }
}

System::TimeSpan RootsData::GetFlowRateTime(int number) const
{
    switch (number)
    {
    case (1): return flowRateTime1_;
    case (2): return flowRateTime2_;
    case (3): return flowRateTime3_;
    case (4): return flowRateTime4_;
    case (5): return flowRateTime5_;
    case (6): return flowRateTime6_;
    default: return System::TimeSpan();
    }
}

void RootsData::SetRootEnable(int number, bool state)
{
    switch (number)
    {
    case (1): root1Enable_ = state; break;
    case (2): root2Enable_ = state; break;
    case (3): root3Enable_ = state; break;
    case (4): root4Enable_ = state; break;
    case (5): root5Enable_ = state; break;
    case (6): root6Enable_ = state; break;
    default: break;
    }
}

bool RootsData::GetRootEnable(int number)
{
    switch (number)
    {
    case (1): return root1Enable_;
    case (2): return root2Enable_;
    case (3): return root3Enable_;
    case (4): return root4Enable_;
    case (5): return root5Enable_;
    case (6): return root6Enable_;
    default: return false;
    }
}

////////////
/// BUA Data
////////////
void BuaData::SetPressure(int num, float press)
{
    switch (num)
    {
    case (1): SetPressure1(press); break;
    case (2): SetPressure2(press); break;
    default: break;
    }
}

void BuaData::SetCoord(int num, int coord)
{
    switch (num)
    {
    case (1): SetCoordX(coord); break;
    case (2): SetCoordY(coord); break;
    case (3): SetCoordZ(coord); break;
    default: break;
    }
}

void BuaData::SetTankStatus(int number, int status)
{
    switch (number)
    {
    case (1): tank1Status_ = status; break;
    case (2): tank2Status_ = status; break;
    default: break;
    }
}

int BuaData::GetTankStatus(int number)
{
    switch (number)
    {
    case (1): return tank1Status_; break;
    case (2): return tank2Status_; break;
    default: return 0;
    }
}

LightData::LightData()
{
    redEnabled.reserve(LightMaxAddress);
    whiteEnabled.reserve(LightMaxAddress);
    fanEnabled.reserve(LightMaxAddress);
}

void LightData::SetPhotoperiod(float photoperiod)
{
    photoperiod_ = photoperiod;
}

float LightData::GetPhotoperiod()
{
    return photoperiod_;
}

void LightData::SetWhiteLightPower(int power)
{
    whiteLightPower_ = power;
}

void LightData::SetRedLightPower(int power)
{
    redLightPower_ = power;
}

void LightData::SetFanPower(int power)
{
    fanPower_ = power;
}

int LightData::GetWhiteLightPower()
{
    return whiteLightPower_;
}

int LightData::GetRedLightPower()
{
    return redLightPower_;
}

int LightData::GetFanPower()
{
    return fanPower_;
}

void LightData::SetRedEnabledFlags(int index, bool flag) // FIXIT: Пока не работает как надо!!!
{
    redEnabled[index] = flag;
}

bool LightData::IsRedEnabledFlag(int index) // FIXIT: Пока не работает как надо!!!
{
    return redEnabled[index];
}

//////////////////
/// AirFilter Data
//////////////////
void AirFilterData::SetData(int num, float value)
{
    switch (num)
    {
    case (1): SetTemperature(value); break;
    case (2): SetHumidity(value); break;
    case (3): SetFanBlowerState(value); break;
    default: break;
    }
}

void MkVmData::SetData(int num, float value)
{
    switch (num)
    {
    case (1): SetTemperature(value); break;
    case (2): SetHumidity(value); break;
    default: break;
    }
}
