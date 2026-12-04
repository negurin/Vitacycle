#pragma once

#include "LogDelegate.h"
#include "ModbusManager.h"
#include "VtcData.h"

using namespace System::Threading;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;

ref class RootsCtrl;
ref class BuaCtrl;
ref class LightCtrl;

///
/// 
///
enum class ConveyerStatus
{
	Disable,
	Enable,
	Stop,
	Initializing,
	RootsIrrigation,
	RootsStartBubbleRemoving,
	RootsBubbleRemoving,
	RootsBubbleRemovalDelay,
	RootsWaitingForPressureDrop,
	BuaWaterEnrichment,
	BuaFillingTheTank,
	BuaStarting,
	BuaReadState,
	BuaIdle,
	LightBright,
	LightBlack,
	LightTurningOn,
	LightTurningOff,
};

public ref class Conveyer
{
public:
	Conveyer(ModbusManager^ mdbs, LogDelegate^ logger, RootsData* roots, BuaData* bua, LightData* light);
	~Conveyer();
	!Conveyer();

public:
	event LogDelegate^ OnLog;

protected:
	LogDelegate^ logger_;

private:
	ModbusManager^ mdbs_;
	RootsData* roots_;
	BuaData* bua_;
	LightData* light_;

	BuaCtrl^ buaCtrl_;
	LightCtrl^ lightCtrl_;
	RootsCtrl^ roots1Ctrl_;
	RootsCtrl^ roots2Ctrl_;
	List<RootsCtrl^>^ rootsCtrl_; // INFO: All roots modules

	volatile bool isConveyerActive_;
	int pollIntervalMs_;
	Thread^ conveyerThread_;
	ConveyerStatus status_ = ConveyerStatus::Disable;

private:
	void ConveyerWorker();
	void Log(String^ message);

	void SetStatus(ConveyerStatus status);
	void LogStatus(ConveyerStatus status);

public:
	void Start();
	void Start(int intervalMs);
	void Stop();
	void Abort();
	bool IsConveyerActive();

private:
	static const int DefaultPollIntervalMs = 1000;
	static const int DelayOnStart = 1000;
	static const int MaxRootsModules = 6;

private:
	System::DateTime lastPoll;

public:
	ConveyerStatus GetStatus();
	ConveyerStatus GetBuaStatus();
	ConveyerStatus GetLightStatus();
	ConveyerStatus GetRootStatus(int number);
};

/// <summary>
/// Base class for Vitacycle conveyer system
/// </summary>
public ref class SubsControl abstract
{
public:
	SubsControl(ModbusManager^ mdbs, LogDelegate^ logger);
	~SubsControl();
	!SubsControl();

protected:
	LogDelegate^ logger_;

public:
	property ConveyerStatus Status { ConveyerStatus get() { return status_; } }
	property String^ Name { String^ get() { return name_; } void set(String^ name) { name_ = name; } }

protected:
	ModbusManager^ mdbs_;
	ConveyerStatus status_;
	String^ name_;

public:
	virtual void StartAutomation();
	virtual void StopAutomation();
	virtual void UpdateAutomation();

private:
	void SetActuatorState(int state, int number, int cmdNumber);

protected:
	virtual void StartPump(int number, int cmdNumber);
	virtual void StopPump(int number, int cmdNumber);
	virtual void OpenValve(int number, int cmdNumber);
	virtual void CloseValve(int number, int cmdNumber);
	virtual void SetStatus(ConveyerStatus status);

	void Log(String^ message);

protected:
	static const int Tank1 = 1;
	static const int Tank2 = 2;
	static const int BtStateOff = 0;
	static const int BtStateOn = 1;
	static const int OneSecondMs = 1000;
	static const int OneMinuteMs = 60000;
};

/// <summary>
/// Roots logical control
/// </summary>
public ref class RootsCtrl : public SubsControl
{
public:
	RootsCtrl(ModbusManager^ mdbs, LogDelegate^ logger, RootsData* roots, BuaData* bua, int rootNumber);
	~RootsCtrl();
	!RootsCtrl();

private:
	RootsData* roots_;
	BuaData* bua_;
	String^ specify_;
	Stopwatch^ flowRateTimer_;

public:
	property String^ Specify { String^ get() { return specify_; } void set(String^ spec) { specify_ = spec; } }
	property int RootNumber { int get() { return rootNumber_; } void set(int number) { rootNumber_ = number; } }
	property int RootAngleA { int get() { return rootAngleA_; } void set(int number) { rootAngleA_ = number; } }
	property int RootAngleB { int get() { return rootAngleB_; } void set(int number) { rootAngleB_ = number; } }
	property float Press { float get() { return press_; } void set(float press) { press_ = press; } }
	property float Angle { float get() { return angle_; } void set(float angle) { angle_ = angle; } }
	property int Count { int get() { return count_; } void set(int count) { count_ = count; } }
	property bool IsIrrigation { bool get() { return irrigateRootsCount_ > 0; } }
	property int IrrigateRootsCount { int get() { return irrigateRootsCount_; } void set(int count) { irrigateRootsCount_ = count; } }

private:
	static const int BubbleRemovingPumpCycleAmount = 10;
	static const int PressHi = 892;
	static const int PressLo = 778;
	static const float PressHiKPa = -0.7f; //-0.5f; //-0.8f;
	static const float PressLoKPa = -0.9f; //-0.7f; //-1.5f;
	static const int AngleWide = 15; // Angle wide, degree
	static int irrigateRootsCount_ = 0;

private:
	float press_ = 0;
	float angle_ = 0;
	int count_ = 0;
	System::DateTime timer_;

	int rootNumber_;
	int rootAngleA_;
	int rootAngleB_;

public:
	void StartAutomation() override;
	void StopAutomation() override;
	void UpdateAutomation() override;

protected:
	void StartPump(int number, int cmdNumber) override;
	void StopPump(int number, int cmdNumber) override;
	void OpenValve(int number, int cmdNumber) override;
	void CloseValve(int number, int cmdNumber) override;
	void SetStatus(ConveyerStatus status) override;

private:
	void StartRootPump(int number);
	void StopRootPump(int number);
	void StartBuaPump(int number);
	void StopBuaPump(int number);
	void OpenRootValve(int number);
	void CloseRootValve(int number);

private:
	int GetRootPumpState(int number);
	int GetRootValveState(int number);
	int GetBuaPumpState(int number);

private:
	bool IsWorkAngle(float angle, int angleA, int angleB);
};

///
/// Bua logical control
///
public ref class BuaCtrl : public SubsControl
{
public:
	BuaCtrl(ModbusManager^ mdbs, LogDelegate^ logger, BuaData* bua);
	~BuaCtrl();
	!BuaCtrl();

private:
	BuaData* bua_;

private:
	static const int DefaultActiveTank = 1;
	int pressHi_ = 550;
	int pressLo_ = 300;
	float press_ = 0;
	System::DateTime timer_;
	bool isTank1Full_ = false;
	bool isTank2Full_ = false;
	bool isTank1Empty_ = false;
	bool isTank2Empty_ = false;
	int fillingTank_ = 0;

public:
	void StartAutomation() override;
	void StopAutomation() override;
	void UpdateAutomation() override;

protected:
	void StartPump(int number, int cmdNumber) override;
	void StopPump(int number, int cmdNumber) override;
	void OpenValve(int number, int cmdNumber) override;
	void CloseValve(int number, int cmdNumber) override;
	void SetStatus(ConveyerStatus status) override;
	void SetFilllingTank();
	void SetSprinkleTank();
	void GetTank1State();
	void GetTank2State();
	void ReadState();

private:
	void GetTankState(bool% isTankFull, bool% isTankEmpty, float pressure);
};

///
/// Light logical control
/// 
public ref class LightCtrl : public SubsControl
{
public:
	LightCtrl(ModbusManager^ mdbs, LogDelegate^ logger, LightData* light);
	~LightCtrl();
	!LightCtrl();

private:
	LightData* light_;

private:
	System::DateTime timer_;
	float photoperiod_;
	int brightness_ = 75; // INFO: Percent (not used)
	int fanPower_ = 100; // INFO: Percent (not used)

public:
	void StartAutomation() override;
	void StopAutomation() override;
	void UpdateAutomation() override;
	void SetStatus(ConveyerStatus status) override;

public:
	void TurnOnLight();
	void TurnOffLight();
};
