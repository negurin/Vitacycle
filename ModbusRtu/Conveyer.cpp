#include <msclr/marshal_cppstd.h>
#include "Conveyer.h"

using namespace msclr::interop;

Conveyer::Conveyer(ModbusManager^ mdbs, LogDelegate^ logger, RootsData* roots, BuaData* bua, LightData* light)
	: mdbs_(mdbs), logger_(logger), roots_(roots), bua_(bua), light_(light),
	isConveyerActive_(false), pollIntervalMs_(DefaultPollIntervalMs)
{
	if (mdbs == nullptr) throw gcnew System::ArgumentNullException("mdbs");
	if (logger == nullptr) throw gcnew System::ArgumentNullException("logger");
	if (roots == nullptr) throw gcnew System::ArgumentNullException("roots");
	if (bua == nullptr) throw gcnew System::ArgumentNullException("bua");
	if (light == nullptr) throw gcnew System::ArgumentNullException("light");

	buaCtrl_ = gcnew BuaCtrl(mdbs_, logger_, bua_);
	lightCtrl_ = gcnew LightCtrl(mdbs_, logger_, light_);

	rootsCtrl_ = gcnew List<RootsCtrl^>();

	for (int i = 0; i < MaxRootsModules; i++)
		rootsCtrl_->Add(gcnew RootsCtrl(mdbs_, logger_, roots_, bua_, i + 1));
}

Conveyer::~Conveyer()
{
	this->!Conveyer();
}

Conveyer::!Conveyer()
{
	Stop();
}

void Conveyer::Start()
{
	Start(DefaultPollIntervalMs);
}

void Conveyer::Start(int intervalMs)
{
	if (isConveyerActive_)
		return;

	pollIntervalMs_ = intervalMs;
	isConveyerActive_ = true;

	lastPoll = System::DateTime::Now;
	lastPoll = lastPoll.AddMilliseconds(DelayOnStart);

	SetStatus(ConveyerStatus::Enable);

	buaCtrl_->StartAutomation();
	lightCtrl_->StartAutomation();

	for each (RootsCtrl ^ root in rootsCtrl_)
		root->StartAutomation();

	conveyerThread_ = gcnew Thread(gcnew ThreadStart(this, &Conveyer::ConveyerWorker));
	conveyerThread_->IsBackground = true;
	conveyerThread_->Start();
}

void Conveyer::Stop()
{
	buaCtrl_->StopAutomation();
	lightCtrl_->StopAutomation();

	for each (RootsCtrl ^ root in rootsCtrl_)
		root->StopAutomation();
}

void Conveyer::Abort()
{
	if (isConveyerActive_)
	{
		isConveyerActive_ = false;
		SetStatus(ConveyerStatus::Disable);
	}

	if (conveyerThread_ != nullptr && conveyerThread_->IsAlive)
	{
		conveyerThread_->Join(2000);

		if (conveyerThread_->IsAlive)
			conveyerThread_->Abort();

		conveyerThread_ = nullptr;
	}
}

bool Conveyer::IsConveyerActive()
{
	return isConveyerActive_;
}

void Conveyer::SetStatus(ConveyerStatus status)
{
	status_ = status;
	LogStatus(status);
}

void Conveyer::LogStatus(ConveyerStatus status)
{
	switch (status)
	{
	case (ConveyerStatus::Disable): Log("Conveyer: Остановлен"); break;
	case (ConveyerStatus::Enable): Log("Conveyer: Включен"); break;
	default: break;
	}
}

double msElapsedSinceMarker(DateTime time)
{
	return (System::DateTime::Now - time).TotalMilliseconds;
}

void Conveyer::ConveyerWorker()
{
	while (isConveyerActive_)
	{
		if (msElapsedSinceMarker(lastPoll) >= pollIntervalMs_)
		{
			buaCtrl_->UpdateAutomation();
			lightCtrl_->UpdateAutomation();

			for each (RootsCtrl ^ root in rootsCtrl_)
				root->UpdateAutomation();

			if (rootsCtrl_[0]->Status == ConveyerStatus::Disable &&
				rootsCtrl_[1]->Status == ConveyerStatus::Disable &&
				rootsCtrl_[2]->Status == ConveyerStatus::Disable &&
				rootsCtrl_[3]->Status == ConveyerStatus::Disable &&
				rootsCtrl_[4]->Status == ConveyerStatus::Disable &&
				rootsCtrl_[5]->Status == ConveyerStatus::Disable &&
				buaCtrl_->Status == ConveyerStatus::Disable &&
				lightCtrl_->Status == ConveyerStatus::Disable)
			{
				Abort();
			}

			lastPoll = System::DateTime::Now;
		}
		else
		{
			if (!isConveyerActive_)
				break;
		}

		Sleep(1);
	}
}

ConveyerStatus Conveyer::GetStatus()
{
	return status_;
}

ConveyerStatus Conveyer::GetBuaStatus()
{
	return buaCtrl_->Status;
}

ConveyerStatus Conveyer::GetRootStatus(int number)
{
	return rootsCtrl_[number - 1]->Status;
}

ConveyerStatus Conveyer::GetLightStatus()
{
	return lightCtrl_->Status;
}

void Conveyer::Log(String^ message)
{
	OnLog(message);
}

///
/// Subsystem control
/// 
SubsControl::SubsControl(ModbusManager^ mdbs, LogDelegate^ logger) : mdbs_(mdbs), logger_(logger), status_(ConveyerStatus::Disable)
{
	if (mdbs == nullptr) throw gcnew System::ArgumentNullException("mdbs");
	if (logger == nullptr) throw gcnew System::ArgumentNullException("logger");
}

SubsControl::~SubsControl()
{
	this->!SubsControl();
}

SubsControl::!SubsControl()
{
}

void SubsControl::Log(String^ message)
{
	logger_(message);
};

void SubsControl::StartPump(int number, int cmdNumber)
{
	SetActuatorState(BtStateOn, number, cmdNumber);
}

void SubsControl::StopPump(int number, int cmdNumber)
{
	SetActuatorState(BtStateOff, number, cmdNumber);
}

void SubsControl::OpenValve(int number, int cmdNumber)
{
	SetActuatorState(BtStateOn, number, cmdNumber);
}

void SubsControl::CloseValve(int number, int cmdNumber)
{
	SetActuatorState(BtStateOff, number, cmdNumber);
}

void SubsControl::StartAutomation()
{
}

void SubsControl::StopAutomation()
{
}

void SubsControl::UpdateAutomation()
{
}

void SubsControl::SetActuatorState(int state, int number, int cmdNumber)
{
	if (mdbs_->IsPollingActive())
	{
		mdbs_->commands[cmdNumber]->Value = state;
		mdbs_->commands[cmdNumber]->Enabled = true;
	}
}

void SubsControl::SetStatus(ConveyerStatus status)
{
	status_ = status;
}

/// <summary>
/// Roots logical control
/// </summary>
RootsCtrl::RootsCtrl(ModbusManager^ mdbs, LogDelegate^ logger, RootsData* roots, BuaData* bua, int rootNumber) : SubsControl(mdbs, logger), roots_(roots), bua_(bua)
{
	if (roots == nullptr) throw gcnew System::ArgumentNullException("roots");
	if (bua == nullptr) throw gcnew System::ArgumentNullException("bua");

	flowRateTimer_ = gcnew Stopwatch();

	Name = "КМ" + rootNumber;
	RootNumber = rootNumber;
	RootAngleA = roots_->GetRootAngleA(rootNumber);
	RootAngleB = roots_->GetRootAngleB(rootNumber);
}

RootsCtrl::~RootsCtrl()
{
	this->!RootsCtrl();
}

RootsCtrl::!RootsCtrl()
{
	StopAutomation();
}

void RootsCtrl::UpdateAutomation()
{
	if (roots_->GetRootEnable(RootNumber))
	{
		Angle = roots_->GetAngle();
		Press = roots_->GetPressure(RootNumber);
		PressHiThreshold = roots_->GetRootPressHi(RootNumber);
		PressLoThreshold = roots_->GetRootPressLo(RootNumber);
		roots_->SetFlowRateMs(RootNumber, flowRateTimer_->ElapsedMilliseconds);
		roots_->SetFlowRateTime(RootNumber, flowRateTimer_->Elapsed);

		if (Status == ConveyerStatus::Initializing) // INFO: Initialize Roots
		{
			if (Press >= PressHiThreshold)
				SetStatus(ConveyerStatus::RootsStartBubbleRemoving);
			else if (Press <= PressLoThreshold)
			{
				//if (IsWorkAngle(Angle, RootAngleA, RootAngleB))
					SetStatus(ConveyerStatus::RootsIrrigation);
			}
			else
			{
				//if (IsWorkAngle(Angle, RootAngleA, RootAngleB))
					SetStatus(ConveyerStatus::RootsIrrigation);
			}
		}
		else if (Status == ConveyerStatus::RootsIrrigation) // INFO: Режим полива (Irrigation)
		{
			if (IsWorkAngle(Angle, RootAngleA, RootAngleB))
			{
				if (Press < PressHiThreshold && bua_->SprinkleTank > 0)
				{
					if (GetRootPumpState(RootNumber) == BtStateOn)
						StopRootPump(RootNumber);

					if (GetRootPumpState(RootNumber) == BtStateOff)
					{
						if (GetRootValveState(RootNumber) == BtStateOff)
							OpenRootValve(RootNumber);

						if (GetRootValveState(RootNumber) == BtStateOn)
						{
							if (bua_->SprinkleTank == Tank1)
							{
								if (GetBuaPumpState(bua_->Pump2) == BtStateOn)
									StopBuaPump(bua_->Pump2);

								if (GetBuaPumpState(bua_->Pump1) == BtStateOff && GetBuaPumpState(bua_->Pump2) == BtStateOff)
									StartBuaPump(bua_->Pump1);
							}
							else if (bua_->SprinkleTank == Tank2)
							{
								if (GetBuaPumpState(bua_->Pump1) == BtStateOn)
									StopBuaPump(bua_->Pump1);

								if (GetBuaPumpState(bua_->Pump2) == BtStateOff && GetBuaPumpState(bua_->Pump1) == BtStateOff)
									StartBuaPump(bua_->Pump2);
							}
						}

						if (GetBuaPumpState(bua_->Pump1) == BtStateOn || GetBuaPumpState(bua_->Pump2) == BtStateOn)
							if (flowRateTimer_->IsRunning == false)
								flowRateTimer_->Start();
					}
				}
				else if (Press >= PressHiThreshold)
				{
					SetStatus(ConveyerStatus::RootsStartBubbleRemoving);
				}
			}
			else
			{
				if (GetBuaPumpState(bua_->Pump1) == BtStateOn)
					StopBuaPump(bua_->Pump1);

				if (GetBuaPumpState(bua_->Pump2) == BtStateOn)
					StopBuaPump(bua_->Pump2);

				if (GetBuaPumpState(bua_->Pump1) == BtStateOff &&
					GetBuaPumpState(bua_->Pump2) == BtStateOff &&
					GetRootValveState(RootNumber) == BtStateOn)
				{
					CloseRootValve(RootNumber);

					if (flowRateTimer_->IsRunning)
						flowRateTimer_->Stop();
				}
			}
		}
		else if (Status == ConveyerStatus::RootsStartBubbleRemoving) // INFO: Включение режима удаления пузырей
		{
			/// INFO: Включаем режим удаления пузырей только если насосы подачи воды выключены
			/// (этот режим выполняется только либо при старте конвейера, либо после режима полива)

			if (GetBuaPumpState(bua_->Pump1) == BtStateOn)
				StopBuaPump(bua_->Pump1);

			if (GetBuaPumpState(bua_->Pump2) == BtStateOn)
				StopBuaPump(bua_->Pump2);

			if (GetBuaPumpState(bua_->Pump1) == BtStateOff &&
				GetBuaPumpState(bua_->Pump2) == BtStateOff &&
				GetRootValveState(RootNumber) == BtStateOn)
			{
				CloseRootValve(RootNumber);

				if (flowRateTimer_->IsRunning)
					flowRateTimer_->Stop();
			}

			if (GetRootPumpState(RootNumber) == BtStateOff &&
				GetRootValveState(RootNumber) == BtStateOff)
				StartRootPump(RootNumber);

			if (GetRootPumpState(RootNumber) == BtStateOn &&
				GetRootValveState(RootNumber) == BtStateOff)
			{
				timer_ = System::DateTime::Now;
				SetStatus(ConveyerStatus::RootsBubbleRemoving);
				Count = 0;
			}
		}
		else if (Status == ConveyerStatus::RootsBubbleRemoving) // INFO: Режим удаления пузырей
		{
			if (GetBuaPumpState(bua_->Pump1) == BtStateOn)
				StopBuaPump(bua_->Pump1);

			if (GetBuaPumpState(bua_->Pump2) == BtStateOn)
				StopBuaPump(bua_->Pump2);

			if (GetBuaPumpState(bua_->Pump1) == BtStateOff &&
				GetBuaPumpState(bua_->Pump2) == BtStateOff &&
				GetRootValveState(RootNumber) == BtStateOn)
			{
				CloseRootValve(RootNumber);

				if (flowRateTimer_->IsRunning)
					flowRateTimer_->Stop();
			}

			if (msElapsedSinceMarker(timer_) >= OneMinuteMs)
			{
				if (GetRootPumpState(RootNumber) == BtStateOn)
					StopRootPump(RootNumber);

				if (GetRootPumpState(RootNumber) == BtStateOff)
				{
					Count++;
					timer_ = System::DateTime::Now;

					if (Count >= BubbleRemovingPumpCycleAmount)
						SetStatus(ConveyerStatus::RootsWaitingForPressureDrop);
					else
						SetStatus(ConveyerStatus::RootsBubbleRemovalDelay);
				}
			}
		}
		else if (Status == ConveyerStatus::RootsBubbleRemovalDelay) // INFO: Delay
		{
			if (msElapsedSinceMarker(timer_) > 10 * OneSecondMs) // INFO: 10 sec
			{
				if (GetRootValveState(RootNumber) == BtStateOn)
					CloseRootValve(RootNumber);

				if (GetRootPumpState(RootNumber) == BtStateOff && GetRootValveState(RootNumber) == BtStateOff)
					StartRootPump(RootNumber);

				if (GetRootPumpState(RootNumber) == BtStateOn &&
					GetRootValveState(RootNumber) == BtStateOff)
				{
					timer_ = System::DateTime::Now;
					SetStatus(ConveyerStatus::RootsBubbleRemoving);
				}
			}
			else if (Press <= PressLoThreshold)
			{
				if (IsWorkAngle(Angle, RootAngleA, RootAngleB))
					SetStatus(ConveyerStatus::RootsIrrigation);
			}
		}
		else if (Status == ConveyerStatus::RootsWaitingForPressureDrop) // INFO: Ожидание понижения давления
		{
			if (msElapsedSinceMarker(timer_) > 10 * OneMinuteMs) // INFO: Wait 10 minutes
			{
				if (GetRootValveState(RootNumber) == BtStateOn)
					CloseRootValve(RootNumber);

				if (GetRootPumpState(RootNumber) == BtStateOff && GetRootValveState(RootNumber) == BtStateOff)
					StartRootPump(RootNumber);

				if (GetRootPumpState(RootNumber) == BtStateOn &&
					GetRootValveState(RootNumber) == BtStateOff)
				{
					timer_ = System::DateTime::Now;
					SetStatus(ConveyerStatus::RootsBubbleRemoving);
				}
			}
			else if (Press <= PressLoThreshold)
			{
				if (IsWorkAngle(Angle, RootAngleA, RootAngleB))
					SetStatus(ConveyerStatus::RootsIrrigation);
			}
		}
		else if (Status == ConveyerStatus::Stop) // INFO: Остановка конвейера
		{
			if (flowRateTimer_->IsRunning)
				flowRateTimer_->Stop();

			if (GetRootPumpState(RootNumber) == BtStateOn)
				StopRootPump(RootNumber);

			if (GetRootValveState(RootNumber) == BtStateOn &&
				GetRootPumpState(RootNumber) == BtStateOff)
				CloseRootValve(RootNumber);

			if (GetRootPumpState(RootNumber) == BtStateOff &&
				GetRootValveState(RootNumber) == BtStateOff)
			{
				SetStatus(ConveyerStatus::Disable);
			}
		}
	}
}

void RootsCtrl::StartPump(int number, int cmdNumber)
{
	cmdNumber <= mdbs_->ReadBuaRegsCmd ? Specify = "(БУА)" : Specify = "";

	SubsControl::StartPump(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Start pump N", number, Specify));
}

void RootsCtrl::StopPump(int number, int cmdNumber)
{
	cmdNumber <= mdbs_->ReadBuaRegsCmd ? Specify = "(БУА)" : Specify = "";

	SubsControl::StopPump(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Stop pump N", number, Specify));
}

void RootsCtrl::OpenValve(int number, int cmdNumber)
{
	cmdNumber <= mdbs_->ReadBuaRegsCmd ? Specify = "(БУА)" : Specify = "";

	SubsControl::OpenValve(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Open valve V", number, Specify));
}

void RootsCtrl::CloseValve(int number, int cmdNumber)
{
	cmdNumber <= mdbs_->ReadBuaRegsCmd ? Specify = "(БУА)" : Specify = "";

	SubsControl::CloseValve(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Close valve V", number, Specify));
}

void RootsCtrl::SetStatus(ConveyerStatus status)
{
	status_ = status;

	switch (status)
	{
	case (ConveyerStatus::Stop): Log(String::Join(" ", "\t", Name, ": Остановка")); break;
	case (ConveyerStatus::Disable): Log(String::Join(" ", "\t", Name, ": Остановлен")); break;
	case (ConveyerStatus::Initializing): Log(String::Join(" ", "\t", Name, ": Инициализация")); break;
	case (ConveyerStatus::RootsIrrigation): Log(String::Join(" ", "\t", Name, ": Режим полива (угол = " + roots_->GetAngle() + ")")); break;
	case (ConveyerStatus::RootsStartBubbleRemoving): Log(String::Join(" ", "\t", Name, ": Запуск режима удаления пузырей")); break;
	case (ConveyerStatus::RootsBubbleRemoving): Log(String::Join(" ", "\t", Name, ": Режим удаления пузырей")); break;
	case (ConveyerStatus::RootsBubbleRemovalDelay): Log(String::Join(" ", "\t", Name, ": Режим удаления пузырей (пауза)")); break;
	case (ConveyerStatus::RootsWaitingForPressureDrop): Log(String::Join(" ", "\t", Name, ": Ожидание понижения давления")); break;
	default: break;
	}
}

void RootsCtrl::StartRootPump(int number)
{
	switch (number)
	{
	case (1): StartPump(roots_->Pump1, mdbs_->WriteRootPump1Cmd); break;
	case (2): StartPump(roots_->Pump2, mdbs_->WriteRootPump2Cmd); break;
	case (3): StartPump(roots_->Pump3, mdbs_->WriteRootPump3Cmd); break;
	case (4): StartPump(roots_->Pump4, mdbs_->WriteRootPump4Cmd); break;
	case (5): StartPump(roots_->Pump5, mdbs_->WriteRootPump5Cmd); break;
	case (6): StartPump(roots_->Pump6, mdbs_->WriteRootPump6Cmd); break;
	default: break;
	}
}

void RootsCtrl::StopRootPump(int number)
{
	switch (number)
	{
	case (1): StopPump(roots_->Pump1, mdbs_->WriteRootPump1Cmd); break;
	case (2): StopPump(roots_->Pump2, mdbs_->WriteRootPump2Cmd); break;
	case (3): StopPump(roots_->Pump3, mdbs_->WriteRootPump3Cmd); break;
	case (4): StopPump(roots_->Pump4, mdbs_->WriteRootPump4Cmd); break;
	case (5): StopPump(roots_->Pump5, mdbs_->WriteRootPump5Cmd); break;
	case (6): StopPump(roots_->Pump6, mdbs_->WriteRootPump6Cmd); break;
	default: break;
	}
}

void RootsCtrl::StartBuaPump(int number)
{
	switch (number)
	{
	case (1): StartPump(bua_->Pump1, mdbs_->WriteBuaPump1Cmd); break;
	case (2): StartPump(bua_->Pump2, mdbs_->WriteBuaPump2Cmd); break;
	case (3): StartPump(bua_->Pump3, mdbs_->WriteBuaPump3Cmd); break;
	case (4): StartPump(bua_->Pump4, mdbs_->WriteBuaPump4Cmd); break;
	case (5): StartPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd); break;
	default: break;
	}
}

void RootsCtrl::StopBuaPump(int number)
{
	switch (number)
	{
	case (1): StopPump(bua_->Pump1, mdbs_->WriteBuaPump1Cmd); break;
	case (2): StopPump(bua_->Pump2, mdbs_->WriteBuaPump2Cmd); break;
	case (3): StopPump(bua_->Pump3, mdbs_->WriteBuaPump3Cmd); break;
	case (4): StopPump(bua_->Pump4, mdbs_->WriteBuaPump4Cmd); break;
	case (5): StopPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd); break;
	default: break;
	}
}

void RootsCtrl::OpenRootValve(int number)
{
	switch (number)
	{
	case (1): OpenValve(roots_->Valve1, mdbs_->WriteRootValve1Cmd); break;
	case (2): OpenValve(roots_->Valve2, mdbs_->WriteRootValve2Cmd); break;
	case (3): OpenValve(roots_->Valve3, mdbs_->WriteRootValve3Cmd); break;
	case (4): OpenValve(roots_->Valve4, mdbs_->WriteRootValve4Cmd); break;
	case (5): OpenValve(roots_->Valve5, mdbs_->WriteRootValve5Cmd); break;
	case (6): OpenValve(roots_->Valve6, mdbs_->WriteRootValve6Cmd); break;
	default: break;
	}
}

void RootsCtrl::CloseRootValve(int number)
{
	switch (number)
	{
	case (1): CloseValve(roots_->Valve1, mdbs_->WriteRootValve1Cmd); break;
	case (2): CloseValve(roots_->Valve2, mdbs_->WriteRootValve2Cmd); break;
	case (3): CloseValve(roots_->Valve3, mdbs_->WriteRootValve3Cmd); break;
	case (4): CloseValve(roots_->Valve4, mdbs_->WriteRootValve4Cmd); break;
	case (5): CloseValve(roots_->Valve5, mdbs_->WriteRootValve5Cmd); break;
	case (6): CloseValve(roots_->Valve6, mdbs_->WriteRootValve6Cmd); break;
	default: break;
	}
}

int RootsCtrl::GetRootPumpState(int number)
{
	switch (number)
	{
	case (1): return roots_->GetPumpState(roots_->Pump1);
	case (2): return roots_->GetPumpState(roots_->Pump2);
	case (3): return roots_->GetPumpState(roots_->Pump3);
	case (4): return roots_->GetPumpState(roots_->Pump4);
	case (5): return roots_->GetPumpState(roots_->Pump5);
	case (6): return roots_->GetPumpState(roots_->Pump6);
	default: return -1;
	}
}

int RootsCtrl::GetRootValveState(int number)
{
	switch (number)
	{
	case (1): return roots_->GetValveState(roots_->Valve1);
	case (2): return roots_->GetValveState(roots_->Valve2);
	case (3): return roots_->GetValveState(roots_->Valve3);
	case (4): return roots_->GetValveState(roots_->Valve4);
	case (5): return roots_->GetValveState(roots_->Valve5);
	case (6): return roots_->GetValveState(roots_->Valve6);
	default: return -1;
	}
}

int RootsCtrl::GetBuaPumpState(int number)
{
	switch (number)
	{
	case (1): return bua_->GetPumpState(bua_->Pump1);
	case (2): return bua_->GetPumpState(bua_->Pump2);
	case (3): return bua_->GetPumpState(bua_->Pump3);
	case (4): return bua_->GetPumpState(bua_->Pump4);
	case (5): return bua_->GetPumpState(bua_->Pump5);
	default: return -1;
	}
}

bool RootsCtrl::IsWorkAngle(float angle, int angleA, int angleB)
{
	return (angleA - AngleWide <= angle && angle <= angleA + AngleWide) ||
		(angleB - AngleWide <= angle && angle <= angleB + AngleWide);
}

void RootsCtrl::StartAutomation()
{
	if (roots_->GetRootEnable(RootNumber))
	{
		Count = 0;
		//bua_->SprinkleTank = 2;

		Log("\t КМ" + RootNumber + " : Угол A = " + RootAngleA + " ± 15°");
		Log("\t КМ" + RootNumber + " : Угол B = " + RootAngleB + " ± 15°");

		SetStatus(ConveyerStatus::Initializing);
	}
}

void RootsCtrl::StopAutomation()
{
	if (roots_->GetRootEnable(RootNumber))
	{
		if (flowRateTimer_->IsRunning)
			flowRateTimer_->Stop();

		SetStatus(ConveyerStatus::Stop);

		Log("\t " + Name + " : Расход воды = " + flowRateTimer_->Elapsed.ToString() +
			" (" + flowRateTimer_->ElapsedMilliseconds.ToString() + " мс)");
	}
}


///
/// Bua logical control
/// 
BuaCtrl::BuaCtrl(ModbusManager^ mdbs, LogDelegate^ logger, BuaData* bua) : SubsControl(mdbs, logger), bua_(bua)
{
	if (bua == nullptr) throw gcnew System::ArgumentNullException("bua");

	Name = "БУА";

	tank1_ = gcnew Tank();
	tank2_ = gcnew Tank();
}

BuaCtrl::~BuaCtrl()
{
	this->!BuaCtrl();
}

BuaCtrl::!BuaCtrl()
{
	StopAutomation();
}

void BuaCtrl::StartPump(int number, int cmdNumber)
{
	SubsControl::StartPump(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Start pump N", number));
}

void BuaCtrl::StopPump(int number, int cmdNumber)
{
	SubsControl::StopPump(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Stop pump N", number));
}

void BuaCtrl::OpenValve(int number, int cmdNumber)
{
	SubsControl::OpenValve(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Open valve V", number));
}

void BuaCtrl::CloseValve(int number, int cmdNumber)
{
	SubsControl::CloseValve(number, cmdNumber);
	Log(String::Join(" ", "\t", Name, ": Close valve V", number));
}

void BuaCtrl::SetStatus(ConveyerStatus status)
{
	status_ = status;

	switch (status)
	{
	case (ConveyerStatus::Stop): Log(String::Join(" ", "\t", Name, ": Остановка")); break;
	case (ConveyerStatus::Disable): Log(String::Join(" ", "\t", Name, ": Остановлен")); break;
	case (ConveyerStatus::Initializing): Log(String::Join(" ", "\t", Name, ": Инициализация")); break;
	case (ConveyerStatus::BuaWaterEnrichment): Log(String::Join(" ", "\t", Name, ": Обогащение воды")); break;
	case (ConveyerStatus::BuaFillingTheTank): Log(String::Join(" ", "\t", Name, ": Наполнение резервуара РВ " + FillingTank)); break;
	case (ConveyerStatus::BuaDischarge): Log(String::Join(" ", "\t", Name, ": Слив в резервуар РВ " + DischargeTank)); break;
	case (ConveyerStatus::BuaIdle): Log(String::Join(" ", "\t", Name, ": Водные резервуары полны")); break;
	default: break;
	}
}

void BuaCtrl::SetTankState()
{
	//DischargeTank = Tank0;
	//bua_->SprinkleTank = Tank0;

	if (IsTank1Full && FillingTank == Tank1)
		FillingTank = Tank0;

	if (IsTank2Full && FillingTank == Tank2)
		FillingTank = Tank0;

	if (IsTank1Empty && IsTank2Empty)
	{
		FillingTank = Tank1;
		DischargeTank = Tank2;
		bua_->SprinkleTank = Tank0;
	}
	else if (IsTank1Partial && IsTank2Empty)
	{
		FillingTank = Tank2;
		DischargeTank = Tank0;
		bua_->SprinkleTank = Tank1;
	}
	else if (IsTank1Full && IsTank2Empty)
	{
		DischargeTank = Tank2;
		bua_->SprinkleTank = Tank1;
	}
	else if (IsTank1Empty && IsTank2Partial)
	{
		FillingTank = Tank1;
		DischargeTank = Tank0;
		bua_->SprinkleTank = Tank2;
	}
	else if (IsTank1Partial && IsTank2Partial)
	{
		if (bua_->SprinkleTank == Tank0)
			bua_->SprinkleTank = Tank1;

		if (DischargeTank == Tank0 && FillingTank == Tank0)
			DischargeTank = Tank2;
	}
	else if (IsTank1Full && IsTank2Partial)
	{
		DischargeTank = Tank2;
		bua_->SprinkleTank = Tank1;
	}
	else if (IsTank1Empty && IsTank2Full)
	{
		DischargeTank = Tank1;
		bua_->SprinkleTank = Tank2;
	}
	else if (IsTank1Partial && IsTank2Full)
	{
		DischargeTank = Tank1;
		bua_->SprinkleTank = Tank2;
	}
	else if (IsTank1Full && IsTank2Full)
	{
		FillingTank = Tank0;
		DischargeTank = Tank0;
		bua_->SprinkleTank = Tank1;
	}
}

void BuaCtrl::GetTank1State()
{
	GetTankState(isTank1Full_, isTank1Empty_, bua_->GetPressure1());
}

void BuaCtrl::GetTank2State()
{
	GetTankState(isTank2Full_, isTank2Empty_, bua_->GetPressure2());
}

void BuaCtrl::UpdateTankStatus()
{
	if (FillingTank > Tank0)
		bua_->SetTankStatus(FillingTank, bua_->TankStatusFilling);

	if (bua_->SprinkleTank > Tank0)
		bua_->SetTankStatus(bua_->SprinkleTank, bua_->TankStatusSprinkle);

	if (DischargeTank > Tank0)
		bua_->SetTankStatus(DischargeTank, bua_->TankStatusDischarge);
}

void BuaCtrl::GetTankState(bool% isTankFull, bool% isTankEmpty, float pressure)
{
	if (pressure >= pressHi_)
	{
		isTankFull = true;
		isTankEmpty = false;
	}
	else if (pressure <= pressLo_)
	{
		isTankFull = false;
		isTankEmpty = true;
	}
	else
	{
		isTankFull = false;
		isTankEmpty = false;
	}
}

void BuaCtrl::ReadState()
{
	GetTank1State();
	GetTank2State();

	SetTankState();
	UpdateTankStatus();

	if (FillingTank > Tank0)
	{
		if (bua_->GetConduct() < bua_->GetConductLo())
		{
			if (Status != ConveyerStatus::BuaWaterEnrichment)
				SetStatus(ConveyerStatus::BuaWaterEnrichment);
		}
		else if (bua_->GetConduct() >= bua_->GetConductLo())
		{
			if (Status != ConveyerStatus::BuaFillingTheTank)
				SetStatus(ConveyerStatus::BuaFillingTheTank);
		}
	}
	else
	{
		if (bua_->GetConduct() >= bua_->GetConductHi() && DischargeTank > Tank0)
		{
			SetStatus(ConveyerStatus::BuaDischarge);
		}
		else if (Status != ConveyerStatus::BuaIdle)
			SetStatus(ConveyerStatus::BuaIdle);
	}
}

void BuaCtrl::UpdateAutomation()
{
	if (Status == ConveyerStatus::Initializing) // INFO: Initialize conveyer
	{
		GetTank1State();
		GetTank2State();

		SetTankState();


		Log(String::Join(" ", "\t", Name, ": Резервуар для наполнения:", FillingTank));
		Log(String::Join(" ", "\t", Name, ": Резервуар для полива:", bua_->SprinkleTank));
		Log(String::Join(" ", "\t", Name, ": Резервуар для слива:", DischargeTank));

		timer_ = System::DateTime::Now;

		SetStatus(ConveyerStatus::BuaStarting);
	}
	else if (Status == ConveyerStatus::BuaStarting) // INFO: theshitcode
	{
		if (bua_->GetPumpState(bua_->Pump4) == BtStateOff)
			StartPump(bua_->Pump4, mdbs_->WriteBuaPump4Cmd);

		if (bua_->GetPumpState(bua_->Pump4) == BtStateOn)
			ReadState();
	}
	else if (Status == ConveyerStatus::BuaWaterEnrichment) // INFO: Обогащение воды
	{
		if (bua_->GetPumpState(bua_->Pump5) == BtStateOn)
			StopPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOff)
		{
			if (bua_->GetValveState(bua_->Valve1) == BtStateOn)
				CloseValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);

			if (bua_->GetValveState(bua_->Valve2) == BtStateOn)
				CloseValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);

			if (bua_->GetValveState(bua_->Valve3) == BtStateOn)
				CloseValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);

			if (bua_->GetValveState(bua_->Valve4) == BtStateOn)
				CloseValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff &&
				bua_->GetValveState(bua_->Valve3) == BtStateOff &&
				bua_->GetValveState(bua_->Valve4) == BtStateOff)
			{
				if (msElapsedSinceMarker(timer_) > OneSecondMs) // INFO: 1 sec
				{
					timer_ = System::DateTime::Now;
					StartPump(bua_->Pump3, mdbs_->WriteBuaPump3Cmd);
				}

				ReadState();
			}
		}
	}
	else if (Status == ConveyerStatus::BuaFillingTheTank) // INFO: Разбавление воды & Наполнение резервуара
	{
		if (FillingTank == Tank1)
		{
			if (bua_->GetValveState(bua_->Valve1) == BtStateOn)
				CloseValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff)
				OpenValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);
		}
		else if (FillingTank == Tank2)
		{
			if (bua_->GetValveState(bua_->Valve2) == BtStateOn)
				CloseValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff)
				OpenValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);
		}

		if (bua_->GetConduct() >= bua_->GetConductHi())
		{
			if (bua_->GetValveState(bua_->Valve3) == BtStateOn)
				CloseValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);

			if ((bua_->GetValveState(bua_->Valve3) == BtStateOff && bua_->GetValveState(bua_->Valve4) == BtStateOff) &&
				(bua_->GetValveState(bua_->Valve1) == BtStateOn || bua_->GetValveState(bua_->Valve2) == BtStateOn))
				OpenValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);
		}
		else
		{
			if (bua_->GetValveState(bua_->Valve4) == BtStateOn)
				CloseValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);

			if ((bua_->GetValveState(bua_->Valve3) == BtStateOff && bua_->GetValveState(bua_->Valve4) == BtStateOff) &&
				(bua_->GetValveState(bua_->Valve1) == BtStateOn || bua_->GetValveState(bua_->Valve2) == BtStateOn))
				OpenValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);
		}

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOff &&
			(bua_->GetValveState(bua_->Valve3) == BtStateOn || bua_->GetValveState(bua_->Valve4) == BtStateOn) &&
			(bua_->GetValveState(bua_->Valve1) == BtStateOn || bua_->GetValveState(bua_->Valve2) == BtStateOn))
			StartPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOn)
			ReadState();
	}
	else if (Status == ConveyerStatus::BuaDischarge)
	{
		if (bua_->GetValveState(bua_->Valve3) == BtStateOn)
			CloseValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);

		if (DischargeTank == Tank1)
		{
			if (bua_->GetValveState(bua_->Valve1) == BtStateOn)
				CloseValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);

			if (bua_->GetValveState(bua_->Valve2) == BtStateOff &&
				bua_->GetValveState(bua_->Valve1) == BtStateOff)
				OpenValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);
		}
		else if (DischargeTank == Tank2)
		{
			if (bua_->GetValveState(bua_->Valve2) == BtStateOn)
				CloseValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff)
				OpenValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);
		}

		if ((bua_->GetValveState(bua_->Valve3) == BtStateOff && bua_->GetValveState(bua_->Valve4) == BtStateOff) &&
			(bua_->GetValveState(bua_->Valve1) == BtStateOn || bua_->GetValveState(bua_->Valve2) == BtStateOn))
			OpenValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOff &&
			bua_->GetValveState(bua_->Valve4) == BtStateOn &&
			(bua_->GetValveState(bua_->Valve1) == BtStateOn || bua_->GetValveState(bua_->Valve2) == BtStateOn))
			StartPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOn)
			ReadState();
	}
	else if (Status == ConveyerStatus::BuaIdle)
	{
		if (bua_->GetPumpState(bua_->Pump5) == BtStateOn)
			StopPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOff)
		{
			if (bua_->GetValveState(bua_->Valve1) == BtStateOn)
				CloseValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);

			if (bua_->GetValveState(bua_->Valve2) == BtStateOn)
				CloseValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);

			if (bua_->GetValveState(bua_->Valve3) == BtStateOn)
				CloseValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);

			if (bua_->GetValveState(bua_->Valve4) == BtStateOn)
				CloseValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff &&
				bua_->GetValveState(bua_->Valve3) == BtStateOff &&
				bua_->GetValveState(bua_->Valve4) == BtStateOff)
			{
				ReadState();
			}
		}
	}
	else if (Status == ConveyerStatus::Stop) // INFO: Остановка конвейера
	{
		if (bua_->GetPumpState(bua_->Pump1) == BtStateOn)
			StopPump(bua_->Pump1, mdbs_->WriteBuaPump1Cmd);

		if (bua_->GetPumpState(bua_->Pump2) == BtStateOn)
			StopPump(bua_->Pump2, mdbs_->WriteBuaPump2Cmd);

		if (bua_->GetPumpState(bua_->Pump3) == BtStateOn)
			StopPump(bua_->Pump3, mdbs_->WriteBuaPump3Cmd);

		if (bua_->GetPumpState(bua_->Pump4) == BtStateOn)
			StopPump(bua_->Pump4, mdbs_->WriteBuaPump4Cmd);

		if (bua_->GetPumpState(bua_->Pump5) == BtStateOn)
			StopPump(bua_->Pump5, mdbs_->WriteBuaPump5Cmd);

		if (bua_->GetPumpState(bua_->Pump1) == BtStateOff &&
			bua_->GetPumpState(bua_->Pump2) == BtStateOff &&
			bua_->GetPumpState(bua_->Pump3) == BtStateOff &&
			bua_->GetPumpState(bua_->Pump4) == BtStateOff &&
			bua_->GetPumpState(bua_->Pump5) == BtStateOff)
		{
			if (bua_->GetValveState(bua_->Valve1) == BtStateOn)
				CloseValve(bua_->Valve1, mdbs_->WriteBuaValve1Cmd);

			if (bua_->GetValveState(bua_->Valve2) == BtStateOn)
				CloseValve(bua_->Valve2, mdbs_->WriteBuaValve2Cmd);

			if (bua_->GetValveState(bua_->Valve3) == BtStateOn)
				CloseValve(bua_->Valve3, mdbs_->WriteBuaValve3Cmd);

			if (bua_->GetValveState(bua_->Valve4) == BtStateOn)
				CloseValve(bua_->Valve4, mdbs_->WriteBuaValve4Cmd);

			if (bua_->GetValveState(bua_->Valve1) == BtStateOff &&
				bua_->GetValveState(bua_->Valve2) == BtStateOff &&
				bua_->GetValveState(bua_->Valve3) == BtStateOff &&
				bua_->GetValveState(bua_->Valve4) == BtStateOff)
			{
				SetStatus(ConveyerStatus::Disable);
			}
		}
	}
}

void BuaCtrl::StartAutomation()
{
	bua_->SprinkleTank = Tank0;

	FillingTank = Tank0;
	DischargeTank = Tank0;

	IsTank1Full = false;
	IsTank2Full = false;
	IsTank1Empty = false;
	IsTank2Empty = false;

	SetStatus(ConveyerStatus::Initializing);
}

void BuaCtrl::StopAutomation()
{
	bua_->SprinkleTank = Tank0;

	FillingTank = Tank0;
	DischargeTank = Tank0;

	IsTank1Full = false;
	IsTank2Full = false;
	IsTank1Empty = false;
	IsTank2Empty = false;

	SetStatus(ConveyerStatus::Stop);
}

/// <summary>
/// Light Logical Control
/// </summary>
/// <param name="mdbs"></param>
/// <param name="logger"></param>
/// <param name="light"></param>
LightCtrl::LightCtrl(ModbusManager^ mdbs, LogDelegate^ logger, LightData* light) : SubsControl(mdbs, logger), light_(light)
{
	if (light == nullptr) throw gcnew System::ArgumentNullException("light");

	Name = "ОСВ";
}

LightCtrl::~LightCtrl()
{
	this->!LightCtrl();
}

LightCtrl::!LightCtrl()
{
	StopAutomation();
}

void LightCtrl::StartAutomation()
{
	photoperiod_ = light_->GetPhotoperiod();

	SetStatus(ConveyerStatus::Initializing);
}

void LightCtrl::StopAutomation()
{
	SetStatus(ConveyerStatus::Stop);
}

void LightCtrl::UpdateAutomation()
{
	if (Status == ConveyerStatus::Initializing)
	{
		//for (int i = 0; i < light_->LightMaxAddress; i++)
		//	Log("Plate " + i + " = " + light_->IsRedEnabledFlag(i));

		timer_ = System::DateTime::Now;
		photoperiod_ = light_->GetPhotoperiod(); // INFO: In minutes
		photoperiod_ *= 60000; // INFO: Convert to milliseconds

		Log("\t Яркость белых светодиодов = " + light_->GetWhiteLightPower());
		Log("\t Яркость красных светодиодов = " + light_->GetRedLightPower());
		Log("\t Мощность вентиляторов = " + light_->GetFanPower());

		Log(String::Join(" ", "\t", Name, ": Фотопериод =", photoperiod_));
		SetStatus(ConveyerStatus::LightTurningOn); // FIXIT: Определять период текущий и переходить в соответствии с ним
	}
	else if (Status == ConveyerStatus::LightTurningOn)
	{
		TurnOnLight();
		SetStatus(ConveyerStatus::LightBright);
	}
	else if (Status == ConveyerStatus::LightTurningOff)
	{
		TurnOffLight();
		SetStatus(ConveyerStatus::LightBlack);
	}
	else if (Status == ConveyerStatus::LightBright)
	{
		if (msElapsedSinceMarker(timer_) > photoperiod_) // INFO:
		{
			SetStatus(ConveyerStatus::LightTurningOff);
			timer_ = System::DateTime::Now;
		}
	}
	else if (Status == ConveyerStatus::LightBlack)
	{
		if (msElapsedSinceMarker(timer_) > photoperiod_) // INFO:
		{
			SetStatus(ConveyerStatus::LightTurningOn);
			timer_ = System::DateTime::Now;
		}
	}
	else if (Status == ConveyerStatus::Stop)
	{
		TurnOffLight();
		SetStatus(ConveyerStatus::Disable);
	}
}

void LightCtrl::SetStatus(ConveyerStatus status)
{
	status_ = status;

	switch (status)
	{
	case (ConveyerStatus::Stop): Log(String::Join(" ", "\t", Name, ": Остановка")); break;
	case (ConveyerStatus::Disable): Log(String::Join(" ", "\t", Name, ": Остановлен")); break;
	case (ConveyerStatus::Initializing): Log(String::Join(" ", "\t", Name, ": Инициализация")); break;
	case (ConveyerStatus::LightBright): Log(String::Join(" ", "\t", Name, ": Период освещения")); break;
	case (ConveyerStatus::LightBlack): Log(String::Join(" ", "\t", Name, ": Период сна")); break;
	default: break;
	}
}

void LightCtrl::TurnOnLight()
{
	for (int i = 0; i < light_->LightMaxAddress * 3; i++)
	{
		int value;

		if ((i >= light_->LightMinAddress) && (i <= light_->LightMaxAddress))
			value = light_->GetWhiteLightPower();
		else if ((i >= light_->LightMaxAddress + 1) && (i <= light_->LightMaxAddress * 2))
			value = light_->GetRedLightPower();
		else value = light_->GetFanPower();

		mdbs_->commands[i + mdbs_->WriteWhiteLight1Cmd]->Value = value;
		mdbs_->commands[i + mdbs_->WriteWhiteLight1Cmd]->Enabled = true;
	}
}

void LightCtrl::TurnOffLight()
{
	for (int i = 0; i < light_->LightMaxAddress * 3; i++)
	{
		int value = 0;

		mdbs_->commands[i + mdbs_->WriteWhiteLight1Cmd]->Value = value;
		mdbs_->commands[i + mdbs_->WriteWhiteLight1Cmd]->Enabled = true;
	}
}
