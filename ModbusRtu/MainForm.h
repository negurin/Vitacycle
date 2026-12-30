#pragma once

#include "ModbusManager.h"
#include "Conveyer.h"
#include "Chart.h"
#include <windows.h>
#pragma comment(lib, "user32.lib")

#pragma managed(push, off)
#include "Modbus.h"
#include "ManagedUtils.h"
#include "Logger.h"
#include "VtcData.h"
#include "Calibrations.h"
#pragma managed(pop)

#pragma warning(push)
#pragma warning(disable : 4471)
#pragma warning(pop)

namespace ModbusRtu
{
	using namespace System;
	using namespace System::Reflection;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;
	using namespace System::Drawing::Text;
	using namespace System::Runtime::InteropServices;
	using namespace System::Threading;
	using namespace System::IO;
	using namespace System::IO::Ports;
	using namespace System::Windows::Forms::DataVisualization::Charting;
	using namespace System::Globalization;

	/// <summary>
	/// Сводка для MainForm
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{





	private: System::Windows::Forms::TabPage^ pageRoots;
	private: System::Windows::Forms::Label^ lblDate;
	private: System::Windows::Forms::Label^ lblTime;

	private: System::Windows::Forms::Button^ btnRootPump5;

	private: System::Windows::Forms::Button^ btnRootPump4;

	private: System::Windows::Forms::Button^ btnRootPump3;

	private: System::Windows::Forms::Button^ btnRootPump2;

	private: System::Windows::Forms::Button^ btnRootValve5;

	private: System::Windows::Forms::Button^ btnRootValve4;

	private: System::Windows::Forms::Button^ btnRootValve3;

	private: System::Windows::Forms::Button^ btnRootValve2;
	private: System::Windows::Forms::Button^ btnRootPump1;

	private: System::Windows::Forms::Button^ btnRootValve1;
	private: System::Windows::Forms::Button^ btnRootPump6;

	private: System::Windows::Forms::Button^ btnRootValve6;
	private: System::Windows::Forms::TextBox^ tbxRootPS6;

	private: System::Windows::Forms::TextBox^ tbxRootPS5;

	private: System::Windows::Forms::TextBox^ tbxRootPS4;

	private: System::Windows::Forms::TextBox^ tbxRootPS3;

	private: System::Windows::Forms::TextBox^ tbxRootPS2;

	private: System::Windows::Forms::TextBox^ tbxRootPS1;

	private: System::Windows::Forms::ToolTip^ toolTipMain;

	private: System::Windows::Forms::CheckBox^ chbDynamicPoll;
	private: System::Windows::Forms::PictureBox^ pbxMain;



	private: System::Windows::Forms::Timer^ timDateTime;

	private: System::Windows::Forms::CheckBox^ chbLightPlates;
	private: System::Windows::Forms::Panel^ pnlMain;

	private: System::Windows::Forms::GroupBox^ gpbLightPanels;

	private: System::Windows::Forms::Label^ lblLightPanel;
	private: System::Windows::Forms::GroupBox^ gpbSubsystems;

	private: System::Windows::Forms::CheckedListBox^ clbSubsystems;

	private: System::Windows::Forms::TabControl^ tcMain;
	private: System::Windows::Forms::TabPage^ pageMain;
	private: System::Windows::Forms::TabPage^ pageBua;
	private: System::Windows::Forms::TabPage^ pageLog;
	private: System::Windows::Forms::TabPage^ pageParams;

	private: System::Windows::Forms::TabPage^ pageLight;

	private: System::Windows::Forms::GroupBox^ gpbLightControl;

	private: System::Windows::Forms::TrackBar^ trbWhiteLight;

	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TrackBar^ trbRedLight;

	private: System::Windows::Forms::TextBox^ tbWhiteLight;
	private: System::Windows::Forms::Button^ btnRedEnable;

	private: System::Windows::Forms::Button^ btnWhiteEnable;

	private: System::Windows::Forms::TextBox^ tbRedLight;
	private: System::Windows::Forms::TextBox^ tbRedLightRaw;
	private: System::Windows::Forms::TextBox^ tbWhiteLightRaw;
	private: System::Windows::Forms::GroupBox^ gpbFanControl;

	private: System::Windows::Forms::TextBox^ tbFanBlowRaw;

	private: System::Windows::Forms::Button^ btnFanEnable;

	private: System::Windows::Forms::TextBox^ tbFanBlow;

	private: System::Windows::Forms::TrackBar^ trbFanBlow;

	private: System::Windows::Forms::Label^ lblFan;
	private: System::Windows::Forms::GroupBox^ gpbTempMonitor;
	private: System::Windows::Forms::TextBox^ tbTemp2;

	private: System::Windows::Forms::TextBox^ tbTemp1;

	private: System::Windows::Forms::Label^ lblTemp2;

	private: System::Windows::Forms::Label^ lblTemp1;

	private: System::Windows::Forms::GroupBox^ gpbUartParams;
	private: System::Windows::Forms::Button^ btnOpenPort;

	private: System::Windows::Forms::ComboBox^ cmbPorts;
	private: System::Windows::Forms::Label^ lblPorts;

	private: System::Windows::Forms::Button^ btnExit;
	private: System::Windows::Forms::Panel^ pnlActions;
	private: System::Windows::Forms::RichTextBox^ rtbLog;

	private: System::ComponentModel::IContainer^ components;

	private: System::Windows::Forms::Button^ btnClosePort;
	private: System::Windows::Forms::ComboBox^ cmbBaudrate;
	private: System::Windows::Forms::Label^ lblBaudrate;
	private: System::Windows::Forms::ComboBox^ cmbParity;

	private: System::Windows::Forms::Label^ lblParity;
	private: System::Windows::Forms::Label^ lblStopBits;
	private: System::Windows::Forms::ComboBox^ cmbStopBits;
	private: System::Windows::Forms::ComboBox^ cmbByteSize;

	private: System::Windows::Forms::Label^ lblDataBits;
	private: System::Windows::Forms::Label^ lblCopyright;

	private: System::Windows::Forms::Button^ btnClearLog;

	private: System::Windows::Forms::Button^ Valve1;
	private: System::Windows::Forms::Button^ Valve2;

	private: System::Windows::Forms::Button^ Valve4;

	private: System::Windows::Forms::Button^ Valve3;
	private: System::Windows::Forms::Button^ Pump1;
	private: System::Windows::Forms::Button^ Pump5;

	private: System::Windows::Forms::Button^ Pump4;

	private: System::Windows::Forms::Button^ Pump3;

	private: System::Windows::Forms::Button^ Pump2;

	private: System::Windows::Forms::PictureBox^ pictureBox2;

	private: System::Windows::Forms::TextBox^ tbxPressure2;
	private: System::Windows::Forms::TextBox^ tbxConductometer;

	private: System::Windows::Forms::Label^ lblPollPeriod;
	private: System::Windows::Forms::NumericUpDown^ nudPollPeriod;
	private: System::Windows::Forms::PictureBox^ pbxVtcBanner;

	private: System::Windows::Forms::CheckedListBox^ chlbLightPlates;
	private: System::Windows::Forms::Label^ lblCurrLightPlate;
	private: System::Windows::Forms::ImageList^ imageList32x32;
	private: System::Windows::Forms::ImageList^ imageList16x16;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::CheckBox^ chbDebugOut;
	private: System::Windows::Forms::Label^ lblBuaTitle;

	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ panel3;
	private: System::Windows::Forms::Splitter^ splitter1;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chartConduct;
	private: System::Windows::Forms::Panel^ pnlChartConduct;

	private: System::Windows::Forms::Button^ btnClearChart;
	private: System::Windows::Forms::Button^ btnZoomReset;
	private: System::Windows::Forms::Label^ lblRootsTitle;
	private: System::Windows::Forms::Button^ btnChartZoomIn;
	private: System::Windows::Forms::Button^ btnChartZoomOut;
	private: System::Windows::Forms::Button^ btnAutoScroll;

	private: System::Windows::Forms::Button^ btnMixWater;

	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Panel^ panel4;
	private: System::Windows::Forms::GroupBox^ gpbBuaParams;

	private: System::Windows::Forms::NumericUpDown^ nudLoThreshold;
	private: System::Windows::Forms::Label^ lblLoThreshold;
	private: System::Windows::Forms::NumericUpDown^ nudHiThreshold;
	private: System::Windows::Forms::Label^ lblHiThreshold;



	private: System::Windows::Forms::CheckBox^ chbN3ImpMode;
	private: System::Windows::Forms::GroupBox^ gpbMakeWaterParams;

	private: System::Windows::Forms::Button^ btnThresholdApply;

	private: System::Windows::Forms::Button^ btnChartSave;
	private: System::Windows::Forms::Button^ btnChartScrollUp;
	private: System::Windows::Forms::Button^ btnChartScrollDown;

	private: System::Windows::Forms::Button^ btnChartScrollRight;
	private: System::Windows::Forms::Button^ btnChartScrollLeft;
	private: System::Windows::Forms::Label^ lblDelayImps;
	private: System::Windows::Forms::NumericUpDown^ nudDelayImpl;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chartPressure;


	private: System::Windows::Forms::Panel^ pnlChartPressure1;
	private: System::Windows::Forms::Button^ btnChartPresScrollRight;
	private: System::Windows::Forms::Button^ btnChartPresScrollLeft;
	private: System::Windows::Forms::Button^ btnChartPresScrollDown;

	private: System::Windows::Forms::Button^ btnChartPresScrollUp;
	private: System::Windows::Forms::Button^ btnChartPresSave;
	private: System::Windows::Forms::Button^ btnChartPresAutoScroll;

	private: System::Windows::Forms::Button^ btnChartPresZoomOut;
	private: System::Windows::Forms::Button^ btnChartPresZoomIn;
	private: System::Windows::Forms::Button^ btnChartPresAutoScale;
	private: System::Windows::Forms::Button^ btnChartPresClear;
	private: System::Windows::Forms::Splitter^ splitter2;
	private: System::Windows::Forms::Button^ btnChartPres1Select;
	private: System::Windows::Forms::Button^ btnChartPres2Select;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Splitter^ splitter3;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chartRootsPress;

	private: System::Windows::Forms::Panel^ pnlRootsPressChart;
	private: System::Windows::Forms::Button^ btnChartRootsSelect2;
	private: System::Windows::Forms::Button^ btnChartRootsSelect1;
	private: System::Windows::Forms::Button^ btnChartRootsScrollRight;

	private: System::Windows::Forms::Button^ btnChartRootsScrollLeft;

	private: System::Windows::Forms::Button^ btnChartRootsScrollDown;

	private: System::Windows::Forms::Button^ btnChartRootsScrollUp;
	private: System::Windows::Forms::Button^ btnChartRootsSave;

	private: System::Windows::Forms::Button^ btnChartRootsAutoScroll;

	private: System::Windows::Forms::Button^ btnChartRootsZoomOut;

	private: System::Windows::Forms::Button^ btnChartRootsZoomIn;

	private: System::Windows::Forms::Button^ btnChartRootsAutoScale;
	private: System::Windows::Forms::Button^ btnChartRootsClear;
	private: System::Windows::Forms::Button^ btnChartRootsSelect6;

	private: System::Windows::Forms::Button^ btnChartRootsSelect5;
	private: System::Windows::Forms::Button^ btnChartRootsSelect4;
	private: System::Windows::Forms::Button^ btnChartRootsSelect3;
	private: System::Windows::Forms::TabPage^ pageConveyer;
	private: System::Windows::Forms::Panel^ pnlConveyer;
	private: System::Windows::Forms::Label^ lblConveyerTitle;
	private: System::Windows::Forms::Button^ btnStartConveyer;
	private: System::Windows::Forms::Label^ lblConveyerStatus;





	private: System::Windows::Forms::Label^ lblConveyerBua;
	private: System::Windows::Forms::Label^ lblConveyerRoot1Status;

	private: System::Windows::Forms::Label^ lblConveyerBuaStatus;
	private: System::Windows::Forms::TextBox^ tbxRootsPosition;
	private: System::Windows::Forms::Label^ lblRootsPosition;
	private: System::Windows::Forms::Label^ lblConveyerLight;
	private: System::Windows::Forms::Label^ lblConveyerLightStatus;
	private: System::Windows::Forms::Label^ lblConveyerPhotoperiod;
	private: System::Windows::Forms::ComboBox^ cmbConveyerPhotoperiod;
	private: System::Windows::Forms::TextBox^ tbxConductometerPu;
	private: System::Windows::Forms::Label^ lblConductometerPu;
	private: System::Windows::Forms::Label^ lblConveyerPhotoperiodSpec;
	private: System::Windows::Forms::Label^ lblDataPoint;
	private: System::Windows::Forms::Label^ lblAirFilterTemperature;
	private: System::Windows::Forms::TextBox^ tbxAirFilterHumidity;
	private: System::Windows::Forms::TextBox^ tbxAirFilterTemperature;
	private: System::Windows::Forms::Label^ lblAirFilterHumidity;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chartAirFilter;
	private: System::Windows::Forms::Panel^ pnlAirFilterChartButtons;
	private: System::Windows::Forms::Button^ btnChartAirFilterSelect2;

	private: System::Windows::Forms::Button^ btnChartAirFilterSelect1;
	private: System::Windows::Forms::Button^ btnChartAirFilterScrollRight;


	private: System::Windows::Forms::Button^ btnChartAirFilterScrollLeft;

	private: System::Windows::Forms::Button^ btnChartAirFilterScrollDown;

	private: System::Windows::Forms::Button^ btnChartAirFilterScrollUp;
	private: System::Windows::Forms::Button^ btnChartAirFilterSave;


	private: System::Windows::Forms::Button^ btnChartAirFilterAutoScroll;

	private: System::Windows::Forms::Button^ btnChartAirFilterZoomOut;
	private: System::Windows::Forms::Button^ btnChartAirFilterZoomIn;
	private: System::Windows::Forms::Button^ btnChartAirFilterAutoScale;
	private: System::Windows::Forms::Button^ btnChartAirFilterClear;

	private: System::Windows::Forms::Panel^ pnlRootsDebugOut;
	private: System::Windows::Forms::RichTextBox^ rtbDebugOut;
	private: System::Windows::Forms::Splitter^ splitter4;
	private: System::Windows::Forms::Label^ lblRootsDataPointCount;
	private: System::Windows::Forms::NumericUpDown^ nudChartHistory;
	private: System::Windows::Forms::Label^ lblChartHistory;
	private: System::Windows::Forms::Label^ lblAirFilterTitle;


	private: System::Windows::Forms::TextBox^ tbxRootsHumidity;

	private: System::Windows::Forms::TextBox^ tbxRootsTemperature;

	private: System::Windows::Forms::Label^ lblRootsHumidity;

	private: System::Windows::Forms::Label^ lblRootsTemperature;
	private: System::Windows::Forms::Panel^ pnlAirFilter;
	private: System::Windows::Forms::Button^ btnChartAirFilterSelect3;
	private: System::Windows::Forms::Button^ btnChartAirFilterSelect4;
	private: System::Windows::Forms::Label^ lblConveyerRoot2Status;



	private: System::Windows::Forms::Label^ lblFanBlowEnable;
	private: System::Windows::Forms::Button^ btnAirFilterFanBlower;
	private: System::Windows::Forms::Button^ btnRootsReset;
	private: System::Windows::Forms::CheckBox^ chbRoot1Enable;
	private: System::Windows::Forms::CheckBox^ chbRoot2Enable;
	private: System::Windows::Forms::CheckBox^ chbLogAutoscroll;
	private: System::Windows::Forms::CheckBox^ chbRoot6Enable;
	private: System::Windows::Forms::Label^ lblConveyerRoot6Status;


	private: System::Windows::Forms::CheckBox^ chbRoot5Enable;
	private: System::Windows::Forms::Label^ lblConveyerRoot5Status;


	private: System::Windows::Forms::CheckBox^ chbRoot4Enable;
	private: System::Windows::Forms::Label^ lblConveyerRoot4Status;


	private: System::Windows::Forms::CheckBox^ chbRoot3Enable;
	private: System::Windows::Forms::Label^ lblConveyerRoot3Status;

	private: System::Windows::Forms::Label^ lblTank2Status;
	private: System::Windows::Forms::Label^ lblTank1Status;
	private: System::Windows::Forms::PictureBox^ pbxConveyerBoard;

	private: System::Windows::Forms::PictureBox^ pbxRootsBoard;

	private: System::Windows::Forms::PictureBox^ pbxLightBoard;


	private: System::Windows::Forms::PictureBox^ pbxBuaBoard;
	private: System::Windows::Forms::PictureBox^ pbxSettingsBoard;
	private: System::Windows::Forms::Label^ lblDescription;

	private: System::Windows::Forms::Label^ lblVersion;
	private: System::Windows::Forms::Label^ lblCopyrightShow;
	private: System::Windows::Forms::Button^ btnSaveLog;
private: System::Windows::Forms::Label^ lblShortRootTemp;
private: System::Windows::Forms::Label^ lblShortRootTempLabel;


private: System::Windows::Forms::Label^ lblShortCondLabel;

private: System::Windows::Forms::Label^ lblShortCond;

private: System::Windows::Forms::Panel^ pnlShortInfo;



























	private: System::Windows::Forms::TextBox^ tbxPressure1;

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MainForm::typeid));
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea5 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend5 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series20 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series21 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Title^ title5 = (gcnew System::Windows::Forms::DataVisualization::Charting::Title());
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea6 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend6 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series22 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Title^ title6 = (gcnew System::Windows::Forms::DataVisualization::Charting::Title());
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea7 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend7 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series23 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series24 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series25 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series26 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Title^ title7 = (gcnew System::Windows::Forms::DataVisualization::Charting::Title());
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea8 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend8 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series27 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series28 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series29 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series30 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series31 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series32 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series33 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series34 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series35 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series36 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series37 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Series^ series38 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			System::Windows::Forms::DataVisualization::Charting::Title^ title8 = (gcnew System::Windows::Forms::DataVisualization::Charting::Title());
			this->gpbUartParams = (gcnew System::Windows::Forms::GroupBox());
			this->nudChartHistory = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblChartHistory = (gcnew System::Windows::Forms::Label());
			this->chbDebugOut = (gcnew System::Windows::Forms::CheckBox());
			this->chbDynamicPoll = (gcnew System::Windows::Forms::CheckBox());
			this->nudPollPeriod = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblPollPeriod = (gcnew System::Windows::Forms::Label());
			this->lblStopBits = (gcnew System::Windows::Forms::Label());
			this->cmbStopBits = (gcnew System::Windows::Forms::ComboBox());
			this->cmbByteSize = (gcnew System::Windows::Forms::ComboBox());
			this->lblDataBits = (gcnew System::Windows::Forms::Label());
			this->cmbParity = (gcnew System::Windows::Forms::ComboBox());
			this->lblParity = (gcnew System::Windows::Forms::Label());
			this->cmbBaudrate = (gcnew System::Windows::Forms::ComboBox());
			this->lblBaudrate = (gcnew System::Windows::Forms::Label());
			this->btnClosePort = (gcnew System::Windows::Forms::Button());
			this->cmbPorts = (gcnew System::Windows::Forms::ComboBox());
			this->lblPorts = (gcnew System::Windows::Forms::Label());
			this->btnOpenPort = (gcnew System::Windows::Forms::Button());
			this->btnExit = (gcnew System::Windows::Forms::Button());
			this->imageList32x32 = (gcnew System::Windows::Forms::ImageList(this->components));
			this->pnlActions = (gcnew System::Windows::Forms::Panel());
			this->btnSaveLog = (gcnew System::Windows::Forms::Button());
			this->chbLogAutoscroll = (gcnew System::Windows::Forms::CheckBox());
			this->btnClearLog = (gcnew System::Windows::Forms::Button());
			this->lblCopyright = (gcnew System::Windows::Forms::Label());
			this->rtbLog = (gcnew System::Windows::Forms::RichTextBox());
			this->lblBuaTitle = (gcnew System::Windows::Forms::Label());
			this->tbxConductometer = (gcnew System::Windows::Forms::TextBox());
			this->tbxPressure2 = (gcnew System::Windows::Forms::TextBox());
			this->tbxPressure1 = (gcnew System::Windows::Forms::TextBox());
			this->Pump5 = (gcnew System::Windows::Forms::Button());
			this->Pump4 = (gcnew System::Windows::Forms::Button());
			this->Pump3 = (gcnew System::Windows::Forms::Button());
			this->Pump2 = (gcnew System::Windows::Forms::Button());
			this->Pump1 = (gcnew System::Windows::Forms::Button());
			this->Valve4 = (gcnew System::Windows::Forms::Button());
			this->Valve3 = (gcnew System::Windows::Forms::Button());
			this->Valve2 = (gcnew System::Windows::Forms::Button());
			this->Valve1 = (gcnew System::Windows::Forms::Button());
			this->pictureBox2 = (gcnew System::Windows::Forms::PictureBox());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->splitter2 = (gcnew System::Windows::Forms::Splitter());
			this->chartPressure = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->pnlChartPressure1 = (gcnew System::Windows::Forms::Panel());
			this->btnChartPres2Select = (gcnew System::Windows::Forms::Button());
			this->imageList16x16 = (gcnew System::Windows::Forms::ImageList(this->components));
			this->btnChartPres1Select = (gcnew System::Windows::Forms::Button());
			this->btnChartPresScrollRight = (gcnew System::Windows::Forms::Button());
			this->btnChartPresScrollLeft = (gcnew System::Windows::Forms::Button());
			this->btnChartPresScrollDown = (gcnew System::Windows::Forms::Button());
			this->btnChartPresScrollUp = (gcnew System::Windows::Forms::Button());
			this->btnChartPresSave = (gcnew System::Windows::Forms::Button());
			this->btnChartPresAutoScroll = (gcnew System::Windows::Forms::Button());
			this->btnChartPresZoomOut = (gcnew System::Windows::Forms::Button());
			this->btnChartPresZoomIn = (gcnew System::Windows::Forms::Button());
			this->btnChartPresAutoScale = (gcnew System::Windows::Forms::Button());
			this->btnChartPresClear = (gcnew System::Windows::Forms::Button());
			this->splitter1 = (gcnew System::Windows::Forms::Splitter());
			this->chartConduct = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->pnlChartConduct = (gcnew System::Windows::Forms::Panel());
			this->btnChartScrollRight = (gcnew System::Windows::Forms::Button());
			this->btnChartScrollLeft = (gcnew System::Windows::Forms::Button());
			this->btnChartScrollDown = (gcnew System::Windows::Forms::Button());
			this->btnChartScrollUp = (gcnew System::Windows::Forms::Button());
			this->btnChartSave = (gcnew System::Windows::Forms::Button());
			this->btnAutoScroll = (gcnew System::Windows::Forms::Button());
			this->btnChartZoomOut = (gcnew System::Windows::Forms::Button());
			this->btnChartZoomIn = (gcnew System::Windows::Forms::Button());
			this->btnZoomReset = (gcnew System::Windows::Forms::Button());
			this->btnClearChart = (gcnew System::Windows::Forms::Button());
			this->tcMain = (gcnew System::Windows::Forms::TabControl());
			this->pageMain = (gcnew System::Windows::Forms::TabPage());
			this->pnlMain = (gcnew System::Windows::Forms::Panel());
			this->pnlShortInfo = (gcnew System::Windows::Forms::Panel());
			this->lblShortCond = (gcnew System::Windows::Forms::Label());
			this->lblShortCondLabel = (gcnew System::Windows::Forms::Label());
			this->lblShortRootTemp = (gcnew System::Windows::Forms::Label());
			this->lblShortRootTempLabel = (gcnew System::Windows::Forms::Label());
			this->lblCopyrightShow = (gcnew System::Windows::Forms::Label());
			this->lblVersion = (gcnew System::Windows::Forms::Label());
			this->lblDescription = (gcnew System::Windows::Forms::Label());
			this->pbxSettingsBoard = (gcnew System::Windows::Forms::PictureBox());
			this->pbxConveyerBoard = (gcnew System::Windows::Forms::PictureBox());
			this->pbxRootsBoard = (gcnew System::Windows::Forms::PictureBox());
			this->pbxLightBoard = (gcnew System::Windows::Forms::PictureBox());
			this->pbxBuaBoard = (gcnew System::Windows::Forms::PictureBox());
			this->pbxVtcBanner = (gcnew System::Windows::Forms::PictureBox());
			this->lblDate = (gcnew System::Windows::Forms::Label());
			this->lblTime = (gcnew System::Windows::Forms::Label());
			this->pbxMain = (gcnew System::Windows::Forms::PictureBox());
			this->pageLight = (gcnew System::Windows::Forms::TabPage());
			this->gpbLightPanels = (gcnew System::Windows::Forms::GroupBox());
			this->lblCurrLightPlate = (gcnew System::Windows::Forms::Label());
			this->chlbLightPlates = (gcnew System::Windows::Forms::CheckedListBox());
			this->chbLightPlates = (gcnew System::Windows::Forms::CheckBox());
			this->lblLightPanel = (gcnew System::Windows::Forms::Label());
			this->gpbTempMonitor = (gcnew System::Windows::Forms::GroupBox());
			this->tbTemp2 = (gcnew System::Windows::Forms::TextBox());
			this->tbTemp1 = (gcnew System::Windows::Forms::TextBox());
			this->lblTemp2 = (gcnew System::Windows::Forms::Label());
			this->lblTemp1 = (gcnew System::Windows::Forms::Label());
			this->gpbFanControl = (gcnew System::Windows::Forms::GroupBox());
			this->tbFanBlowRaw = (gcnew System::Windows::Forms::TextBox());
			this->btnFanEnable = (gcnew System::Windows::Forms::Button());
			this->tbFanBlow = (gcnew System::Windows::Forms::TextBox());
			this->trbFanBlow = (gcnew System::Windows::Forms::TrackBar());
			this->lblFan = (gcnew System::Windows::Forms::Label());
			this->gpbLightControl = (gcnew System::Windows::Forms::GroupBox());
			this->tbRedLightRaw = (gcnew System::Windows::Forms::TextBox());
			this->tbWhiteLightRaw = (gcnew System::Windows::Forms::TextBox());
			this->btnRedEnable = (gcnew System::Windows::Forms::Button());
			this->btnWhiteEnable = (gcnew System::Windows::Forms::Button());
			this->tbRedLight = (gcnew System::Windows::Forms::TextBox());
			this->trbRedLight = (gcnew System::Windows::Forms::TrackBar());
			this->tbWhiteLight = (gcnew System::Windows::Forms::TextBox());
			this->trbWhiteLight = (gcnew System::Windows::Forms::TrackBar());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->pageBua = (gcnew System::Windows::Forms::TabPage());
			this->panel4 = (gcnew System::Windows::Forms::Panel());
			this->gpbMakeWaterParams = (gcnew System::Windows::Forms::GroupBox());
			this->lblDataPoint = (gcnew System::Windows::Forms::Label());
			this->nudDelayImpl = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblDelayImps = (gcnew System::Windows::Forms::Label());
			this->btnThresholdApply = (gcnew System::Windows::Forms::Button());
			this->nudLoThreshold = (gcnew System::Windows::Forms::NumericUpDown());
			this->nudHiThreshold = (gcnew System::Windows::Forms::NumericUpDown());
			this->lblLoThreshold = (gcnew System::Windows::Forms::Label());
			this->lblHiThreshold = (gcnew System::Windows::Forms::Label());
			this->gpbBuaParams = (gcnew System::Windows::Forms::GroupBox());
			this->chbN3ImpMode = (gcnew System::Windows::Forms::CheckBox());
			this->panel3 = (gcnew System::Windows::Forms::Panel());
			this->lblTank2Status = (gcnew System::Windows::Forms::Label());
			this->lblTank1Status = (gcnew System::Windows::Forms::Label());
			this->lblConductometerPu = (gcnew System::Windows::Forms::Label());
			this->tbxConductometerPu = (gcnew System::Windows::Forms::TextBox());
			this->btnMixWater = (gcnew System::Windows::Forms::Button());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->pageRoots = (gcnew System::Windows::Forms::TabPage());
			this->btnRootsReset = (gcnew System::Windows::Forms::Button());
			this->pnlAirFilter = (gcnew System::Windows::Forms::Panel());
			this->btnAirFilterFanBlower = (gcnew System::Windows::Forms::Button());
			this->lblFanBlowEnable = (gcnew System::Windows::Forms::Label());
			this->lblAirFilterTitle = (gcnew System::Windows::Forms::Label());
			this->tbxAirFilterTemperature = (gcnew System::Windows::Forms::TextBox());
			this->lblAirFilterTemperature = (gcnew System::Windows::Forms::Label());
			this->tbxAirFilterHumidity = (gcnew System::Windows::Forms::TextBox());
			this->lblAirFilterHumidity = (gcnew System::Windows::Forms::Label());
			this->tbxRootsHumidity = (gcnew System::Windows::Forms::TextBox());
			this->lblRootsHumidity = (gcnew System::Windows::Forms::Label());
			this->lblRootsDataPointCount = (gcnew System::Windows::Forms::Label());
			this->lblRootsTemperature = (gcnew System::Windows::Forms::Label());
			this->tbxRootsTemperature = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootsPosition = (gcnew System::Windows::Forms::TextBox());
			this->lblRootsPosition = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->splitter4 = (gcnew System::Windows::Forms::Splitter());
			this->chartAirFilter = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->pnlAirFilterChartButtons = (gcnew System::Windows::Forms::Panel());
			this->btnChartAirFilterSelect4 = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterSelect3 = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterSelect2 = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterSelect1 = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterScrollRight = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterScrollLeft = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterScrollDown = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterScrollUp = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterSave = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterAutoScroll = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterZoomOut = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterZoomIn = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterAutoScale = (gcnew System::Windows::Forms::Button());
			this->btnChartAirFilterClear = (gcnew System::Windows::Forms::Button());
			this->splitter3 = (gcnew System::Windows::Forms::Splitter());
			this->chartRootsPress = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->pnlRootsPressChart = (gcnew System::Windows::Forms::Panel());
			this->btnChartRootsSelect6 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSelect5 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSelect4 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSelect3 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSelect2 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSelect1 = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsScrollRight = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsScrollLeft = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsScrollDown = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsScrollUp = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsSave = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsAutoScroll = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsZoomOut = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsZoomIn = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsAutoScale = (gcnew System::Windows::Forms::Button());
			this->btnChartRootsClear = (gcnew System::Windows::Forms::Button());
			this->lblRootsTitle = (gcnew System::Windows::Forms::Label());
			this->tbxRootPS6 = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootPS5 = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootPS4 = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootPS3 = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootPS2 = (gcnew System::Windows::Forms::TextBox());
			this->tbxRootPS1 = (gcnew System::Windows::Forms::TextBox());
			this->btnRootPump6 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve6 = (gcnew System::Windows::Forms::Button());
			this->btnRootPump5 = (gcnew System::Windows::Forms::Button());
			this->btnRootPump4 = (gcnew System::Windows::Forms::Button());
			this->btnRootPump3 = (gcnew System::Windows::Forms::Button());
			this->btnRootPump2 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve5 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve4 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve3 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve2 = (gcnew System::Windows::Forms::Button());
			this->btnRootPump1 = (gcnew System::Windows::Forms::Button());
			this->btnRootValve1 = (gcnew System::Windows::Forms::Button());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->pageConveyer = (gcnew System::Windows::Forms::TabPage());
			this->pnlConveyer = (gcnew System::Windows::Forms::Panel());
			this->chbRoot6Enable = (gcnew System::Windows::Forms::CheckBox());
			this->lblConveyerRoot6Status = (gcnew System::Windows::Forms::Label());
			this->chbRoot5Enable = (gcnew System::Windows::Forms::CheckBox());
			this->lblConveyerRoot5Status = (gcnew System::Windows::Forms::Label());
			this->chbRoot4Enable = (gcnew System::Windows::Forms::CheckBox());
			this->lblConveyerRoot4Status = (gcnew System::Windows::Forms::Label());
			this->chbRoot3Enable = (gcnew System::Windows::Forms::CheckBox());
			this->lblConveyerRoot3Status = (gcnew System::Windows::Forms::Label());
			this->chbRoot2Enable = (gcnew System::Windows::Forms::CheckBox());
			this->chbRoot1Enable = (gcnew System::Windows::Forms::CheckBox());
			this->lblConveyerRoot2Status = (gcnew System::Windows::Forms::Label());
			this->lblConveyerPhotoperiodSpec = (gcnew System::Windows::Forms::Label());
			this->lblConveyerPhotoperiod = (gcnew System::Windows::Forms::Label());
			this->cmbConveyerPhotoperiod = (gcnew System::Windows::Forms::ComboBox());
			this->lblConveyerLightStatus = (gcnew System::Windows::Forms::Label());
			this->lblConveyerLight = (gcnew System::Windows::Forms::Label());
			this->lblConveyerRoot1Status = (gcnew System::Windows::Forms::Label());
			this->lblConveyerBuaStatus = (gcnew System::Windows::Forms::Label());
			this->lblConveyerBua = (gcnew System::Windows::Forms::Label());
			this->lblConveyerStatus = (gcnew System::Windows::Forms::Label());
			this->btnStartConveyer = (gcnew System::Windows::Forms::Button());
			this->lblConveyerTitle = (gcnew System::Windows::Forms::Label());
			this->pageLog = (gcnew System::Windows::Forms::TabPage());
			this->pageParams = (gcnew System::Windows::Forms::TabPage());
			this->pnlRootsDebugOut = (gcnew System::Windows::Forms::Panel());
			this->rtbDebugOut = (gcnew System::Windows::Forms::RichTextBox());
			this->gpbSubsystems = (gcnew System::Windows::Forms::GroupBox());
			this->clbSubsystems = (gcnew System::Windows::Forms::CheckedListBox());
			this->timDateTime = (gcnew System::Windows::Forms::Timer(this->components));
			this->toolTipMain = (gcnew System::Windows::Forms::ToolTip(this->components));
			this->gpbUartParams->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudChartHistory))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudPollPeriod))->BeginInit();
			this->pnlActions->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->BeginInit();
			this->panel2->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartPressure))->BeginInit();
			this->pnlChartPressure1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartConduct))->BeginInit();
			this->pnlChartConduct->SuspendLayout();
			this->tcMain->SuspendLayout();
			this->pageMain->SuspendLayout();
			this->pnlMain->SuspendLayout();
			this->pnlShortInfo->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxSettingsBoard))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxConveyerBoard))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxRootsBoard))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxLightBoard))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxBuaBoard))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxVtcBanner))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxMain))->BeginInit();
			this->pageLight->SuspendLayout();
			this->gpbLightPanels->SuspendLayout();
			this->gpbTempMonitor->SuspendLayout();
			this->gpbFanControl->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbFanBlow))->BeginInit();
			this->gpbLightControl->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbRedLight))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbWhiteLight))->BeginInit();
			this->pageBua->SuspendLayout();
			this->panel4->SuspendLayout();
			this->gpbMakeWaterParams->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDelayImpl))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudLoThreshold))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudHiThreshold))->BeginInit();
			this->gpbBuaParams->SuspendLayout();
			this->panel3->SuspendLayout();
			this->pageRoots->SuspendLayout();
			this->pnlAirFilter->SuspendLayout();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartAirFilter))->BeginInit();
			this->pnlAirFilterChartButtons->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartRootsPress))->BeginInit();
			this->pnlRootsPressChart->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->pageConveyer->SuspendLayout();
			this->pnlConveyer->SuspendLayout();
			this->pageLog->SuspendLayout();
			this->pageParams->SuspendLayout();
			this->pnlRootsDebugOut->SuspendLayout();
			this->gpbSubsystems->SuspendLayout();
			this->SuspendLayout();
			// 
			// gpbUartParams
			// 
			this->gpbUartParams->Controls->Add(this->nudChartHistory);
			this->gpbUartParams->Controls->Add(this->lblChartHistory);
			this->gpbUartParams->Controls->Add(this->chbDebugOut);
			this->gpbUartParams->Controls->Add(this->chbDynamicPoll);
			this->gpbUartParams->Controls->Add(this->nudPollPeriod);
			this->gpbUartParams->Controls->Add(this->lblPollPeriod);
			this->gpbUartParams->Controls->Add(this->lblStopBits);
			this->gpbUartParams->Controls->Add(this->cmbStopBits);
			this->gpbUartParams->Controls->Add(this->cmbByteSize);
			this->gpbUartParams->Controls->Add(this->lblDataBits);
			this->gpbUartParams->Controls->Add(this->cmbParity);
			this->gpbUartParams->Controls->Add(this->lblParity);
			this->gpbUartParams->Controls->Add(this->cmbBaudrate);
			this->gpbUartParams->Controls->Add(this->lblBaudrate);
			this->gpbUartParams->Controls->Add(this->btnClosePort);
			this->gpbUartParams->Controls->Add(this->cmbPorts);
			this->gpbUartParams->Controls->Add(this->lblPorts);
			this->gpbUartParams->Controls->Add(this->btnOpenPort);
			this->gpbUartParams->Dock = System::Windows::Forms::DockStyle::Top;
			this->gpbUartParams->Location = System::Drawing::Point(3, 3);
			this->gpbUartParams->Name = L"gpbUartParams";
			this->gpbUartParams->Size = System::Drawing::Size(1170, 98);
			this->gpbUartParams->TabIndex = 0;
			this->gpbUartParams->TabStop = false;
			this->gpbUartParams->Text = L"Параметры UART";
			// 
			// nudChartHistory
			// 
			this->nudChartHistory->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1000, 0, 0, 0 });
			this->nudChartHistory->Location = System::Drawing::Point(899, 44);
			this->nudChartHistory->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 20000, 0, 0, 0 });
			this->nudChartHistory->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			this->nudChartHistory->Name = L"nudChartHistory";
			this->nudChartHistory->Size = System::Drawing::Size(121, 20);
			this->nudChartHistory->TabIndex = 18;
			this->nudChartHistory->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 20000, 0, 0, 0 });
			this->nudChartHistory->ValueChanged += gcnew System::EventHandler(this, &MainForm::nudChartHistory_ValueChanged);
			// 
			// lblChartHistory
			// 
			this->lblChartHistory->AutoSize = true;
			this->lblChartHistory->Location = System::Drawing::Point(794, 46);
			this->lblChartHistory->Name = L"lblChartHistory";
			this->lblChartHistory->Size = System::Drawing::Size(105, 13);
			this->lblChartHistory->TabIndex = 17;
			this->lblChartHistory->Text = L"История графиков:";
			// 
			// chbDebugOut
			// 
			this->chbDebugOut->AutoSize = true;
			this->chbDebugOut->Location = System::Drawing::Point(899, 70);
			this->chbDebugOut->Name = L"chbDebugOut";
			this->chbDebugOut->Size = System::Drawing::Size(76, 17);
			this->chbDebugOut->TabIndex = 16;
			this->chbDebugOut->Text = L"Debug out";
			this->chbDebugOut->UseVisualStyleBackColor = true;
			this->chbDebugOut->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbDebugOut_CheckedChanged);
			// 
			// chbDynamicPoll
			// 
			this->chbDynamicPoll->AutoSize = true;
			this->chbDynamicPoll->Enabled = false;
			this->chbDynamicPoll->Location = System::Drawing::Point(769, 70);
			this->chbDynamicPoll->Name = L"chbDynamicPoll";
			this->chbDynamicPoll->Size = System::Drawing::Size(100, 17);
			this->chbDynamicPoll->TabIndex = 15;
			this->chbDynamicPoll->Text = L"Dynamic polling";
			this->chbDynamicPoll->UseVisualStyleBackColor = true;
			this->chbDynamicPoll->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbDynamicPoll_CheckedChanged);
			// 
			// nudPollPeriod
			// 
			this->nudPollPeriod->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			this->nudPollPeriod->Location = System::Drawing::Point(899, 18);
			this->nudPollPeriod->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5000, 0, 0, 0 });
			this->nudPollPeriod->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->nudPollPeriod->Name = L"nudPollPeriod";
			this->nudPollPeriod->Size = System::Drawing::Size(121, 20);
			this->nudPollPeriod->TabIndex = 14;
			this->nudPollPeriod->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 350, 0, 0, 0 });
			// 
			// lblPollPeriod
			// 
			this->lblPollPeriod->AutoSize = true;
			this->lblPollPeriod->Location = System::Drawing::Point(818, 22);
			this->lblPollPeriod->Name = L"lblPollPeriod";
			this->lblPollPeriod->Size = System::Drawing::Size(75, 13);
			this->lblPollPeriod->TabIndex = 12;
			this->lblPollPeriod->Text = L"Poll period, ms";
			// 
			// lblStopBits
			// 
			this->lblStopBits->AutoSize = true;
			this->lblStopBits->Location = System::Drawing::Point(209, 54);
			this->lblStopBits->Name = L"lblStopBits";
			this->lblStopBits->Size = System::Drawing::Size(48, 13);
			this->lblStopBits->TabIndex = 11;
			this->lblStopBits->Text = L"Stop bits";
			// 
			// cmbStopBits
			// 
			this->cmbStopBits->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStopBits->FormatString = L"N0";
			this->cmbStopBits->FormattingEnabled = true;
			this->cmbStopBits->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"1", L"2" });
			this->cmbStopBits->Location = System::Drawing::Point(263, 51);
			this->cmbStopBits->Name = L"cmbStopBits";
			this->cmbStopBits->Size = System::Drawing::Size(121, 21);
			this->cmbStopBits->TabIndex = 10;
			// 
			// cmbByteSize
			// 
			this->cmbByteSize->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbByteSize->FormatString = L"N0";
			this->cmbByteSize->FormattingEnabled = true;
			this->cmbByteSize->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"7", L"8" });
			this->cmbByteSize->Location = System::Drawing::Point(263, 20);
			this->cmbByteSize->Name = L"cmbByteSize";
			this->cmbByteSize->Size = System::Drawing::Size(121, 21);
			this->cmbByteSize->TabIndex = 9;
			// 
			// lblDataBits
			// 
			this->lblDataBits->AutoSize = true;
			this->lblDataBits->Location = System::Drawing::Point(208, 23);
			this->lblDataBits->Name = L"lblDataBits";
			this->lblDataBits->Size = System::Drawing::Size(49, 13);
			this->lblDataBits->TabIndex = 8;
			this->lblDataBits->Text = L"Data bits";
			// 
			// cmbParity
			// 
			this->cmbParity->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbParity->FormattingEnabled = true;
			this->cmbParity->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"NONE", L"ODD", L"EVEN" });
			this->cmbParity->Location = System::Drawing::Point(444, 20);
			this->cmbParity->Name = L"cmbParity";
			this->cmbParity->Size = System::Drawing::Size(121, 21);
			this->cmbParity->TabIndex = 7;
			// 
			// lblParity
			// 
			this->lblParity->AutoSize = true;
			this->lblParity->Location = System::Drawing::Point(405, 23);
			this->lblParity->Name = L"lblParity";
			this->lblParity->Size = System::Drawing::Size(33, 13);
			this->lblParity->TabIndex = 6;
			this->lblParity->Text = L"Parity";
			// 
			// cmbBaudrate
			// 
			this->cmbBaudrate->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbBaudrate->FormatString = L"N0";
			this->cmbBaudrate->FormattingEnabled = true;
			this->cmbBaudrate->Items->AddRange(gcnew cli::array< System::Object^  >(5) { L"9600", L"19200", L"38400", L"57600", L"115200" });
			this->cmbBaudrate->Location = System::Drawing::Point(72, 51);
			this->cmbBaudrate->Name = L"cmbBaudrate";
			this->cmbBaudrate->Size = System::Drawing::Size(121, 21);
			this->cmbBaudrate->TabIndex = 5;
			// 
			// lblBaudrate
			// 
			this->lblBaudrate->AutoSize = true;
			this->lblBaudrate->Location = System::Drawing::Point(16, 54);
			this->lblBaudrate->Name = L"lblBaudrate";
			this->lblBaudrate->Size = System::Drawing::Size(50, 13);
			this->lblBaudrate->TabIndex = 4;
			this->lblBaudrate->Text = L"Baudrate";
			// 
			// btnClosePort
			// 
			this->btnClosePort->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->btnClosePort->Enabled = false;
			this->btnClosePort->Location = System::Drawing::Point(1083, 56);
			this->btnClosePort->Name = L"btnClosePort";
			this->btnClosePort->Size = System::Drawing::Size(79, 31);
			this->btnClosePort->TabIndex = 3;
			this->btnClosePort->Text = L"Close port";
			this->btnClosePort->UseVisualStyleBackColor = true;
			this->btnClosePort->Click += gcnew System::EventHandler(this, &MainForm::btnClosePort_Click);
			// 
			// cmbPorts
			// 
			this->cmbPorts->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPorts->FormattingEnabled = true;
			this->cmbPorts->Location = System::Drawing::Point(72, 20);
			this->cmbPorts->Name = L"cmbPorts";
			this->cmbPorts->Size = System::Drawing::Size(121, 21);
			this->cmbPorts->Sorted = true;
			this->cmbPorts->TabIndex = 2;
			// 
			// lblPorts
			// 
			this->lblPorts->AutoSize = true;
			this->lblPorts->Location = System::Drawing::Point(40, 23);
			this->lblPorts->Name = L"lblPorts";
			this->lblPorts->Size = System::Drawing::Size(26, 13);
			this->lblPorts->TabIndex = 1;
			this->lblPorts->Text = L"Port";
			// 
			// btnOpenPort
			// 
			this->btnOpenPort->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->btnOpenPort->Location = System::Drawing::Point(1083, 19);
			this->btnOpenPort->Name = L"btnOpenPort";
			this->btnOpenPort->Size = System::Drawing::Size(79, 31);
			this->btnOpenPort->TabIndex = 0;
			this->btnOpenPort->Text = L"Open port";
			this->btnOpenPort->UseVisualStyleBackColor = true;
			this->btnOpenPort->Click += gcnew System::EventHandler(this, &MainForm::btnOpenPort_Click);
			// 
			// btnExit
			// 
			this->btnExit->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Right));
			this->btnExit->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnExit->ImageIndex = 1;
			this->btnExit->ImageList = this->imageList32x32;
			this->btnExit->Location = System::Drawing::Point(1090, 5);
			this->btnExit->Name = L"btnExit";
			this->btnExit->Size = System::Drawing::Size(80, 41);
			this->btnExit->TabIndex = 0;
			this->btnExit->Text = L"Выход";
			this->btnExit->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->btnExit->UseVisualStyleBackColor = true;
			this->btnExit->Click += gcnew System::EventHandler(this, &MainForm::btnExit_Click);
			// 
			// imageList32x32
			// 
			this->imageList32x32->ImageStream = (cli::safe_cast<System::Windows::Forms::ImageListStreamer^>(resources->GetObject(L"imageList32x32.ImageStream")));
			this->imageList32x32->TransparentColor = System::Drawing::Color::Transparent;
			this->imageList32x32->Images->SetKeyName(0, L"32x32-vtc_icon.png");
			this->imageList32x32->Images->SetKeyName(1, L"32x32-exit.png");
			this->imageList32x32->Images->SetKeyName(2, L"32x32-settings.png");
			this->imageList32x32->Images->SetKeyName(3, L"32x32-log.png");
			this->imageList32x32->Images->SetKeyName(4, L"32x32-drop.png");
			this->imageList32x32->Images->SetKeyName(5, L"32x32-light.png");
			this->imageList32x32->Images->SetKeyName(6, L"32x32-roots2.png");
			this->imageList32x32->Images->SetKeyName(7, L"32x32-clear-log.png");
			this->imageList32x32->Images->SetKeyName(8, L"32x32-erase.png");
			this->imageList32x32->Images->SetKeyName(9, L"32x32-clear.png");
			this->imageList32x32->Images->SetKeyName(10, L"32x32-scale-max-1.png");
			this->imageList32x32->Images->SetKeyName(11, L"32x32-drops.png");
			this->imageList32x32->Images->SetKeyName(12, L"32x32-vtc_conveyer_2.png");
			this->imageList32x32->Images->SetKeyName(13, L"32x32-save.png");
			this->imageList32x32->Images->SetKeyName(14, L"32x32_vtc_icon_new_3.png");
			// 
			// pnlActions
			// 
			this->pnlActions->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pnlActions->Controls->Add(this->btnSaveLog);
			this->pnlActions->Controls->Add(this->chbLogAutoscroll);
			this->pnlActions->Controls->Add(this->btnClearLog);
			this->pnlActions->Controls->Add(this->lblCopyright);
			this->pnlActions->Controls->Add(this->btnExit);
			this->pnlActions->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlActions->Location = System::Drawing::Point(0, 679);
			this->pnlActions->Name = L"pnlActions";
			this->pnlActions->Size = System::Drawing::Size(1184, 52);
			this->pnlActions->TabIndex = 1;
			// 
			// btnSaveLog
			// 
			this->btnSaveLog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Right));
			this->btnSaveLog->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnSaveLog->ImageIndex = 13;
			this->btnSaveLog->ImageList = this->imageList32x32;
			this->btnSaveLog->Location = System::Drawing::Point(865, 5);
			this->btnSaveLog->Name = L"btnSaveLog";
			this->btnSaveLog->Size = System::Drawing::Size(100, 41);
			this->btnSaveLog->TabIndex = 4;
			this->btnSaveLog->Text = L"Сохранить";
			this->btnSaveLog->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->btnSaveLog->UseVisualStyleBackColor = true;
			this->btnSaveLog->Visible = false;
			this->btnSaveLog->Click += gcnew System::EventHandler(this, &MainForm::btnSaveLog_Click);
			// 
			// chbLogAutoscroll
			// 
			this->chbLogAutoscroll->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Right));
			this->chbLogAutoscroll->AutoSize = true;
			this->chbLogAutoscroll->Checked = true;
			this->chbLogAutoscroll->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chbLogAutoscroll->Location = System::Drawing::Point(738, 18);
			this->chbLogAutoscroll->Name = L"chbLogAutoscroll";
			this->chbLogAutoscroll->Size = System::Drawing::Size(102, 17);
			this->chbLogAutoscroll->TabIndex = 3;
			this->chbLogAutoscroll->Text = L"Автопрокрутка";
			this->chbLogAutoscroll->UseVisualStyleBackColor = true;
			this->chbLogAutoscroll->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbLogAutoscroll_CheckedChanged);
			// 
			// btnClearLog
			// 
			this->btnClearLog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Right));
			this->btnClearLog->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnClearLog->ImageIndex = 7;
			this->btnClearLog->ImageList = this->imageList32x32;
			this->btnClearLog->Location = System::Drawing::Point(971, 5);
			this->btnClearLog->Name = L"btnClearLog";
			this->btnClearLog->Size = System::Drawing::Size(95, 41);
			this->btnClearLog->TabIndex = 2;
			this->btnClearLog->Text = L"Очистить";
			this->btnClearLog->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->btnClearLog->UseVisualStyleBackColor = true;
			this->btnClearLog->Click += gcnew System::EventHandler(this, &MainForm::btnClearLog_Click);
			// 
			// lblCopyright
			// 
			this->lblCopyright->AutoSize = true;
			this->lblCopyright->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->lblCopyright->Font = (gcnew System::Drawing::Font(L"Courier New", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblCopyright->ForeColor = System::Drawing::SystemColors::ControlLight;
			this->lblCopyright->Location = System::Drawing::Point(11, 18);
			this->lblCopyright->Name = L"lblCopyright";
			this->lblCopyright->Size = System::Drawing::Size(95, 16);
			this->lblCopyright->TabIndex = 1;
			this->lblCopyright->Text = L"© Copyright";
			// 
			// rtbLog
			// 
			this->rtbLog->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->rtbLog->Dock = System::Windows::Forms::DockStyle::Fill;
			this->rtbLog->Font = (gcnew System::Drawing::Font(L"Consolas", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->rtbLog->Location = System::Drawing::Point(3, 3);
			this->rtbLog->Name = L"rtbLog";
			this->rtbLog->ReadOnly = true;
			this->rtbLog->Size = System::Drawing::Size(1170, 627);
			this->rtbLog->TabIndex = 2;
			this->rtbLog->Text = L"";
			this->rtbLog->WordWrap = false;
			// 
			// lblBuaTitle
			// 
			this->lblBuaTitle->AutoSize = true;
			this->lblBuaTitle->Location = System::Drawing::Point(18, 12);
			this->lblBuaTitle->Name = L"lblBuaTitle";
			this->lblBuaTitle->Size = System::Drawing::Size(150, 13);
			this->lblBuaTitle->TabIndex = 15;
			this->lblBuaTitle->Text = L"Блок увлажнения и аэрации";
			// 
			// tbxConductometer
			// 
			this->tbxConductometer->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxConductometer->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxConductometer->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxConductometer->Location = System::Drawing::Point(486, 322);
			this->tbxConductometer->Name = L"tbxConductometer";
			this->tbxConductometer->ReadOnly = true;
			this->tbxConductometer->Size = System::Drawing::Size(100, 23);
			this->tbxConductometer->TabIndex = 14;
			this->tbxConductometer->Text = L"0";
			// 
			// tbxPressure2
			// 
			this->tbxPressure2->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxPressure2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxPressure2->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxPressure2->Location = System::Drawing::Point(729, 384);
			this->tbxPressure2->Name = L"tbxPressure2";
			this->tbxPressure2->ReadOnly = true;
			this->tbxPressure2->Size = System::Drawing::Size(100, 23);
			this->tbxPressure2->TabIndex = 13;
			this->tbxPressure2->Text = L"0";
			// 
			// tbxPressure1
			// 
			this->tbxPressure1->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxPressure1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxPressure1->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxPressure1->Location = System::Drawing::Point(729, 32);
			this->tbxPressure1->Name = L"tbxPressure1";
			this->tbxPressure1->ReadOnly = true;
			this->tbxPressure1->Size = System::Drawing::Size(100, 23);
			this->tbxPressure1->TabIndex = 12;
			this->tbxPressure1->Text = L"0";
			// 
			// Pump5
			// 
			this->Pump5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Pump5.Image")));
			this->Pump5->Location = System::Drawing::Point(123, 193);
			this->Pump5->Name = L"Pump5";
			this->Pump5->Size = System::Drawing::Size(52, 52);
			this->Pump5->TabIndex = 10;
			this->Pump5->UseVisualStyleBackColor = true;
			this->Pump5->Click += gcnew System::EventHandler(this, &MainForm::N5_Click);
			// 
			// Pump4
			// 
			this->Pump4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Pump4.Image")));
			this->Pump4->Location = System::Drawing::Point(443, 95);
			this->Pump4->Name = L"Pump4";
			this->Pump4->Size = System::Drawing::Size(52, 52);
			this->Pump4->TabIndex = 9;
			this->Pump4->UseVisualStyleBackColor = true;
			this->Pump4->Click += gcnew System::EventHandler(this, &MainForm::N4_Click);
			// 
			// Pump3
			// 
			this->Pump3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Pump3.Image")));
			this->Pump3->Location = System::Drawing::Point(382, 293);
			this->Pump3->Name = L"Pump3";
			this->Pump3->Size = System::Drawing::Size(52, 52);
			this->Pump3->TabIndex = 8;
			this->Pump3->UseVisualStyleBackColor = true;
			this->Pump3->Click += gcnew System::EventHandler(this, &MainForm::N3_Click);
			// 
			// Pump2
			// 
			this->Pump2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Pump2.Image")));
			this->Pump2->Location = System::Drawing::Point(737, 244);
			this->Pump2->Name = L"Pump2";
			this->Pump2->Size = System::Drawing::Size(52, 52);
			this->Pump2->TabIndex = 7;
			this->Pump2->UseVisualStyleBackColor = true;
			this->Pump2->Click += gcnew System::EventHandler(this, &MainForm::N2_Click);
			// 
			// Pump1
			// 
			this->Pump1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Pump1.Image")));
			this->Pump1->Location = System::Drawing::Point(737, 142);
			this->Pump1->Name = L"Pump1";
			this->Pump1->Size = System::Drawing::Size(52, 52);
			this->Pump1->TabIndex = 6;
			this->Pump1->UseVisualStyleBackColor = true;
			this->Pump1->Click += gcnew System::EventHandler(this, &MainForm::N1_Click);
			// 
			// Valve4
			// 
			this->Valve4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Valve4.Image")));
			this->Valve4->Location = System::Drawing::Point(201, 142);
			this->Valve4->Name = L"Valve4";
			this->Valve4->Size = System::Drawing::Size(52, 52);
			this->Valve4->TabIndex = 4;
			this->Valve4->UseVisualStyleBackColor = true;
			this->Valve4->Click += gcnew System::EventHandler(this, &MainForm::V4_Click);
			// 
			// Valve3
			// 
			this->Valve3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Valve3.Image")));
			this->Valve3->Location = System::Drawing::Point(201, 244);
			this->Valve3->Name = L"Valve3";
			this->Valve3->Size = System::Drawing::Size(52, 52);
			this->Valve3->TabIndex = 3;
			this->Valve3->UseVisualStyleBackColor = true;
			this->Valve3->Click += gcnew System::EventHandler(this, &MainForm::V3_Click);
			// 
			// Valve2
			// 
			this->Valve2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Valve2.Image")));
			this->Valve2->Location = System::Drawing::Point(594, 142);
			this->Valve2->Name = L"Valve2";
			this->Valve2->Size = System::Drawing::Size(52, 52);
			this->Valve2->TabIndex = 2;
			this->Valve2->UseVisualStyleBackColor = true;
			this->Valve2->Click += gcnew System::EventHandler(this, &MainForm::V2_Click);
			// 
			// Valve1
			// 
			this->Valve1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"Valve1.Image")));
			this->Valve1->Location = System::Drawing::Point(594, 244);
			this->Valve1->Name = L"Valve1";
			this->Valve1->Size = System::Drawing::Size(52, 52);
			this->Valve1->TabIndex = 1;
			this->Valve1->Tag = L"";
			this->Valve1->UseVisualStyleBackColor = true;
			this->Valve1->Click += gcnew System::EventHandler(this, &MainForm::V1_Click);
			// 
			// pictureBox2
			// 
			this->pictureBox2->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pictureBox2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox2.Image")));
			this->pictureBox2->Location = System::Drawing::Point(0, 0);
			this->pictureBox2->Name = L"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(920, 443);
			this->pictureBox2->TabIndex = 11;
			this->pictureBox2->TabStop = false;
			// 
			// panel2
			// 
			this->panel2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->panel2->AutoScroll = true;
			this->panel2->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
			this->panel2->BackColor = System::Drawing::SystemColors::Control;
			this->panel2->Controls->Add(this->splitter2);
			this->panel2->Controls->Add(this->chartPressure);
			this->panel2->Controls->Add(this->pnlChartPressure1);
			this->panel2->Controls->Add(this->splitter1);
			this->panel2->Controls->Add(this->chartConduct);
			this->panel2->Controls->Add(this->pnlChartConduct);
			this->panel2->Location = System::Drawing::Point(929, 3);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(244, 604);
			this->panel2->TabIndex = 18;
			// 
			// splitter2
			// 
			this->splitter2->BackColor = System::Drawing::SystemColors::ControlLight;
			this->splitter2->Dock = System::Windows::Forms::DockStyle::Top;
			this->splitter2->Location = System::Drawing::Point(0, 591);
			this->splitter2->Name = L"splitter2";
			this->splitter2->Size = System::Drawing::Size(244, 3);
			this->splitter2->TabIndex = 27;
			this->splitter2->TabStop = false;
			// 
			// chartPressure
			// 
			this->chartPressure->BackColor = System::Drawing::Color::Transparent;
			chartArea5->AxisX->LabelStyle->Format = L"F0";
			chartArea5->AxisX->MajorGrid->Interval = 0;
			chartArea5->AxisX->MinorGrid->LineColor = System::Drawing::Color::Transparent;
			chartArea5->AxisX->ScaleView->SmallScrollMinSize = 0;
			chartArea5->AxisY->InterlacedColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(224)),
				static_cast<System::Int32>(static_cast<System::Byte>(224)), static_cast<System::Int32>(static_cast<System::Byte>(224)));
			chartArea5->AxisY->IntervalAutoMode = System::Windows::Forms::DataVisualization::Charting::IntervalAutoMode::VariableCount;
			chartArea5->AxisY->IsInterlaced = true;
			chartArea5->AxisY->LabelAutoFitMaxFontSize = 12;
			chartArea5->AxisY->LabelStyle->Format = L"F0";
			chartArea5->AxisY->MinorGrid->Enabled = true;
			chartArea5->AxisY->MinorGrid->LineColor = System::Drawing::Color::Silver;
			chartArea5->AxisY->MinorTickMark->Enabled = true;
			chartArea5->AxisY->MinorTickMark->LineColor = System::Drawing::Color::Silver;
			chartArea5->AxisY->Title = L"Давление";
			chartArea5->AxisY->TitleFont = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			chartArea5->CursorX->Interval = 0;
			chartArea5->CursorX->IsUserEnabled = true;
			chartArea5->CursorX->IsUserSelectionEnabled = true;
			chartArea5->CursorY->Interval = 0;
			chartArea5->CursorY->IsUserEnabled = true;
			chartArea5->CursorY->IsUserSelectionEnabled = true;
			chartArea5->Name = L"ChartBuaPress";
			this->chartPressure->ChartAreas->Add(chartArea5);
			this->chartPressure->Dock = System::Windows::Forms::DockStyle::Top;
			legend5->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
			legend5->Name = L"Legend1";
			this->chartPressure->Legends->Add(legend5);
			this->chartPressure->Location = System::Drawing::Point(0, 335);
			this->chartPressure->MinimumSize = System::Drawing::Size(0, 256);
			this->chartPressure->Name = L"chartPressure";
			series20->BorderWidth = 3;
			series20->ChartArea = L"ChartBuaPress";
			series20->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series20->Color = System::Drawing::Color::LimeGreen;
			series20->LabelBorderWidth = 2;
			series20->Legend = L"Legend1";
			series20->LegendText = L"ДД1";
			series20->Name = L"BuaSeriesPress2";
			series20->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series21->BorderWidth = 3;
			series21->ChartArea = L"ChartBuaPress";
			series21->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series21->Color = System::Drawing::Color::RoyalBlue;
			series21->LabelBorderWidth = 2;
			series21->Legend = L"Legend1";
			series21->LegendText = L"ДД2";
			series21->Name = L"BuaSeriesPress1";
			series21->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			this->chartPressure->Series->Add(series20);
			this->chartPressure->Series->Add(series21);
			this->chartPressure->Size = System::Drawing::Size(244, 256);
			this->chartPressure->TabIndex = 26;
			this->chartPressure->Text = L"chartPressure";
			title5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			title5->Name = L"Title1";
			title5->Text = L"Датчики давления";
			this->chartPressure->Titles->Add(title5);
			this->chartPressure->Customize += gcnew System::EventHandler(this, &MainForm::chartPressure1_Customize);
			// 
			// pnlChartPressure1
			// 
			this->pnlChartPressure1->Controls->Add(this->btnChartPres2Select);
			this->pnlChartPressure1->Controls->Add(this->btnChartPres1Select);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresScrollRight);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresScrollLeft);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresScrollDown);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresScrollUp);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresSave);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresAutoScroll);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresZoomOut);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresZoomIn);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresAutoScale);
			this->pnlChartPressure1->Controls->Add(this->btnChartPresClear);
			this->pnlChartPressure1->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlChartPressure1->Location = System::Drawing::Point(0, 297);
			this->pnlChartPressure1->Name = L"pnlChartPressure1";
			this->pnlChartPressure1->Size = System::Drawing::Size(244, 38);
			this->pnlChartPressure1->TabIndex = 25;
			// 
			// btnChartPres2Select
			// 
			this->btnChartPres2Select->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPres2Select->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartPres2Select->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartPres2Select->ImageList = this->imageList16x16;
			this->btnChartPres2Select->Location = System::Drawing::Point(106, 3);
			this->btnChartPres2Select->Name = L"btnChartPres2Select";
			this->btnChartPres2Select->Size = System::Drawing::Size(33, 32);
			this->btnChartPres2Select->TabIndex = 11;
			this->btnChartPres2Select->Text = L"2";
			this->btnChartPres2Select->UseVisualStyleBackColor = false;
			this->btnChartPres2Select->Click += gcnew System::EventHandler(this, &MainForm::btnChartPres2Select_Click);
			// 
			// imageList16x16
			// 
			this->imageList16x16->ImageStream = (cli::safe_cast<System::Windows::Forms::ImageListStreamer^>(resources->GetObject(L"imageList16x16.ImageStream")));
			this->imageList16x16->TransparentColor = System::Drawing::Color::Transparent;
			this->imageList16x16->Images->SetKeyName(0, L"16x16-vtc_icon.png");
			this->imageList16x16->Images->SetKeyName(1, L"16x16-exit.png");
			this->imageList16x16->Images->SetKeyName(2, L"16x16-settings.png");
			this->imageList16x16->Images->SetKeyName(3, L"16x16-log.png");
			this->imageList16x16->Images->SetKeyName(4, L"16x16-drop.png");
			this->imageList16x16->Images->SetKeyName(5, L"16x16-light.png");
			this->imageList16x16->Images->SetKeyName(6, L"16x16-roots.png");
			this->imageList16x16->Images->SetKeyName(7, L"16x16-clear.png");
			this->imageList16x16->Images->SetKeyName(8, L"16x16-scale-max-1.png");
			this->imageList16x16->Images->SetKeyName(9, L"16x16-view-out.png");
			this->imageList16x16->Images->SetKeyName(10, L"16x16-plus.png");
			this->imageList16x16->Images->SetKeyName(11, L"16x16-minus.png");
			this->imageList16x16->Images->SetKeyName(12, L"16x16-forth.png");
			this->imageList16x16->Images->SetKeyName(13, L"16x16-drops.png");
			this->imageList16x16->Images->SetKeyName(14, L"16x16-compr.png");
			this->imageList16x16->Images->SetKeyName(15, L"16x16-save.png");
			this->imageList16x16->Images->SetKeyName(16, L"16x16-up.png");
			this->imageList16x16->Images->SetKeyName(17, L"16x16-down.png");
			this->imageList16x16->Images->SetKeyName(18, L"16x16-right.png");
			this->imageList16x16->Images->SetKeyName(19, L"16x16-left.png");
			this->imageList16x16->Images->SetKeyName(20, L"16x16-vtc_conveyer_2.png");
			// 
			// btnChartPres1Select
			// 
			this->btnChartPres1Select->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPres1Select->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartPres1Select->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartPres1Select->ImageList = this->imageList16x16;
			this->btnChartPres1Select->Location = System::Drawing::Point(89, 3);
			this->btnChartPres1Select->Name = L"btnChartPres1Select";
			this->btnChartPres1Select->Size = System::Drawing::Size(33, 32);
			this->btnChartPres1Select->TabIndex = 10;
			this->btnChartPres1Select->Text = L"1";
			this->btnChartPres1Select->UseVisualStyleBackColor = false;
			this->btnChartPres1Select->Click += gcnew System::EventHandler(this, &MainForm::btnChartPres1Select_Click);
			// 
			// btnChartPresScrollRight
			// 
			this->btnChartPresScrollRight->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresScrollRight->ImageIndex = 18;
			this->btnChartPresScrollRight->ImageList = this->imageList16x16;
			this->btnChartPresScrollRight->Location = System::Drawing::Point(167, 3);
			this->btnChartPresScrollRight->Name = L"btnChartPresScrollRight";
			this->btnChartPresScrollRight->Size = System::Drawing::Size(33, 32);
			this->btnChartPresScrollRight->TabIndex = 9;
			this->btnChartPresScrollRight->UseVisualStyleBackColor = false;
			this->btnChartPresScrollRight->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresScrollRight_Click);
			// 
			// btnChartPresScrollLeft
			// 
			this->btnChartPresScrollLeft->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresScrollLeft->ImageIndex = 19;
			this->btnChartPresScrollLeft->ImageList = this->imageList16x16;
			this->btnChartPresScrollLeft->Location = System::Drawing::Point(158, 3);
			this->btnChartPresScrollLeft->Name = L"btnChartPresScrollLeft";
			this->btnChartPresScrollLeft->Size = System::Drawing::Size(33, 32);
			this->btnChartPresScrollLeft->TabIndex = 8;
			this->btnChartPresScrollLeft->UseVisualStyleBackColor = false;
			this->btnChartPresScrollLeft->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresScrollLeft_Click);
			// 
			// btnChartPresScrollDown
			// 
			this->btnChartPresScrollDown->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresScrollDown->ImageIndex = 17;
			this->btnChartPresScrollDown->ImageList = this->imageList16x16;
			this->btnChartPresScrollDown->Location = System::Drawing::Point(144, 3);
			this->btnChartPresScrollDown->Name = L"btnChartPresScrollDown";
			this->btnChartPresScrollDown->Size = System::Drawing::Size(33, 32);
			this->btnChartPresScrollDown->TabIndex = 7;
			this->btnChartPresScrollDown->UseVisualStyleBackColor = false;
			this->btnChartPresScrollDown->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresScrollDown_Click);
			// 
			// btnChartPresScrollUp
			// 
			this->btnChartPresScrollUp->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresScrollUp->ImageIndex = 16;
			this->btnChartPresScrollUp->ImageList = this->imageList16x16;
			this->btnChartPresScrollUp->Location = System::Drawing::Point(128, 3);
			this->btnChartPresScrollUp->Name = L"btnChartPresScrollUp";
			this->btnChartPresScrollUp->Size = System::Drawing::Size(33, 32);
			this->btnChartPresScrollUp->TabIndex = 6;
			this->btnChartPresScrollUp->UseVisualStyleBackColor = false;
			this->btnChartPresScrollUp->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresScrollUp_Click);
			// 
			// btnChartPresSave
			// 
			this->btnChartPresSave->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresSave->ImageIndex = 15;
			this->btnChartPresSave->ImageList = this->imageList16x16;
			this->btnChartPresSave->Location = System::Drawing::Point(183, 3);
			this->btnChartPresSave->Name = L"btnChartPresSave";
			this->btnChartPresSave->Size = System::Drawing::Size(33, 32);
			this->btnChartPresSave->TabIndex = 5;
			this->btnChartPresSave->UseVisualStyleBackColor = false;
			this->btnChartPresSave->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresSave_Click);
			// 
			// btnChartPresAutoScroll
			// 
			this->btnChartPresAutoScroll->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresAutoScroll->ImageIndex = 12;
			this->btnChartPresAutoScroll->ImageList = this->imageList16x16;
			this->btnChartPresAutoScroll->Location = System::Drawing::Point(64, 3);
			this->btnChartPresAutoScroll->Name = L"btnChartPresAutoScroll";
			this->btnChartPresAutoScroll->Size = System::Drawing::Size(33, 32);
			this->btnChartPresAutoScroll->TabIndex = 4;
			this->btnChartPresAutoScroll->UseVisualStyleBackColor = false;
			this->btnChartPresAutoScroll->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresAutoScroll_Click);
			// 
			// btnChartPresZoomOut
			// 
			this->btnChartPresZoomOut->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresZoomOut->ImageIndex = 11;
			this->btnChartPresZoomOut->ImageList = this->imageList16x16;
			this->btnChartPresZoomOut->Location = System::Drawing::Point(42, 3);
			this->btnChartPresZoomOut->Name = L"btnChartPresZoomOut";
			this->btnChartPresZoomOut->Size = System::Drawing::Size(33, 32);
			this->btnChartPresZoomOut->TabIndex = 3;
			this->btnChartPresZoomOut->UseVisualStyleBackColor = false;
			this->btnChartPresZoomOut->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresZoomOut_Click);
			// 
			// btnChartPresZoomIn
			// 
			this->btnChartPresZoomIn->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresZoomIn->ImageIndex = 10;
			this->btnChartPresZoomIn->ImageList = this->imageList16x16;
			this->btnChartPresZoomIn->Location = System::Drawing::Point(25, 3);
			this->btnChartPresZoomIn->Name = L"btnChartPresZoomIn";
			this->btnChartPresZoomIn->Size = System::Drawing::Size(33, 32);
			this->btnChartPresZoomIn->TabIndex = 2;
			this->btnChartPresZoomIn->UseVisualStyleBackColor = false;
			this->btnChartPresZoomIn->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresZoomIn_Click);
			// 
			// btnChartPresAutoScale
			// 
			this->btnChartPresAutoScale->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresAutoScale->ImageIndex = 9;
			this->btnChartPresAutoScale->ImageList = this->imageList16x16;
			this->btnChartPresAutoScale->Location = System::Drawing::Point(3, 3);
			this->btnChartPresAutoScale->Name = L"btnChartPresAutoScale";
			this->btnChartPresAutoScale->Size = System::Drawing::Size(33, 32);
			this->btnChartPresAutoScale->TabIndex = 1;
			this->btnChartPresAutoScale->UseVisualStyleBackColor = false;
			this->btnChartPresAutoScale->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresAutoScale_Click);
			// 
			// btnChartPresClear
			// 
			this->btnChartPresClear->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartPresClear->ImageIndex = 7;
			this->btnChartPresClear->ImageList = this->imageList16x16;
			this->btnChartPresClear->Location = System::Drawing::Point(206, 3);
			this->btnChartPresClear->Name = L"btnChartPresClear";
			this->btnChartPresClear->Size = System::Drawing::Size(33, 32);
			this->btnChartPresClear->TabIndex = 0;
			this->btnChartPresClear->UseVisualStyleBackColor = false;
			this->btnChartPresClear->Click += gcnew System::EventHandler(this, &MainForm::btnChartPresClear_Click);
			// 
			// splitter1
			// 
			this->splitter1->BackColor = System::Drawing::SystemColors::ControlLight;
			this->splitter1->Dock = System::Windows::Forms::DockStyle::Top;
			this->splitter1->Location = System::Drawing::Point(0, 294);
			this->splitter1->Name = L"splitter1";
			this->splitter1->Size = System::Drawing::Size(244, 3);
			this->splitter1->TabIndex = 24;
			this->splitter1->TabStop = false;
			// 
			// chartConduct
			// 
			this->chartConduct->BackColor = System::Drawing::Color::Transparent;
			chartArea6->AxisX->LabelStyle->Format = L"F0";
			chartArea6->AxisX->MajorGrid->Interval = 0;
			chartArea6->AxisX->MinorGrid->LineColor = System::Drawing::Color::Transparent;
			chartArea6->AxisX->ScaleView->SmallScrollMinSize = 0;
			chartArea6->AxisY->InterlacedColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(224)),
				static_cast<System::Int32>(static_cast<System::Byte>(224)), static_cast<System::Int32>(static_cast<System::Byte>(224)));
			chartArea6->AxisY->IntervalAutoMode = System::Windows::Forms::DataVisualization::Charting::IntervalAutoMode::VariableCount;
			chartArea6->AxisY->IsInterlaced = true;
			chartArea6->AxisY->LabelAutoFitMaxFontSize = 12;
			chartArea6->AxisY->LabelStyle->Format = L"F0";
			chartArea6->AxisY->MinorGrid->Enabled = true;
			chartArea6->AxisY->MinorGrid->LineColor = System::Drawing::Color::Silver;
			chartArea6->AxisY->MinorTickMark->Enabled = true;
			chartArea6->AxisY->MinorTickMark->LineColor = System::Drawing::Color::Silver;
			chartArea6->AxisY->Title = L"Значение, мкСм/см";
			chartArea6->AxisY->TitleFont = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			chartArea6->CursorX->Interval = 0;
			chartArea6->CursorX->IsUserEnabled = true;
			chartArea6->CursorX->IsUserSelectionEnabled = true;
			chartArea6->CursorY->Interval = 0;
			chartArea6->CursorY->IsUserEnabled = true;
			chartArea6->CursorY->IsUserSelectionEnabled = true;
			chartArea6->Name = L"ChartBuaCond";
			this->chartConduct->ChartAreas->Add(chartArea6);
			this->chartConduct->Dock = System::Windows::Forms::DockStyle::Top;
			legend6->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
			legend6->Name = L"Legend1";
			this->chartConduct->Legends->Add(legend6);
			this->chartConduct->Location = System::Drawing::Point(0, 38);
			this->chartConduct->MinimumSize = System::Drawing::Size(0, 256);
			this->chartConduct->Name = L"chartConduct";
			series22->BorderWidth = 3;
			series22->ChartArea = L"ChartBuaCond";
			series22->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series22->Color = System::Drawing::Color::RoyalBlue;
			series22->IsVisibleInLegend = false;
			series22->LabelBorderWidth = 2;
			series22->Legend = L"Legend1";
			series22->LegendText = L"ДК";
			series22->Name = L"SeriesConduct";
			series22->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			this->chartConduct->Series->Add(series22);
			this->chartConduct->Size = System::Drawing::Size(244, 256);
			this->chartConduct->TabIndex = 23;
			this->chartConduct->Text = L"chartConductometer";
			title6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			title6->Name = L"Title1";
			title6->Text = L"Показания кондуктометра";
			this->chartConduct->Titles->Add(title6);
			this->chartConduct->Customize += gcnew System::EventHandler(this, &MainForm::chartConduct_Customize);
			// 
			// pnlChartConduct
			// 
			this->pnlChartConduct->Controls->Add(this->btnChartScrollRight);
			this->pnlChartConduct->Controls->Add(this->btnChartScrollLeft);
			this->pnlChartConduct->Controls->Add(this->btnChartScrollDown);
			this->pnlChartConduct->Controls->Add(this->btnChartScrollUp);
			this->pnlChartConduct->Controls->Add(this->btnChartSave);
			this->pnlChartConduct->Controls->Add(this->btnAutoScroll);
			this->pnlChartConduct->Controls->Add(this->btnChartZoomOut);
			this->pnlChartConduct->Controls->Add(this->btnChartZoomIn);
			this->pnlChartConduct->Controls->Add(this->btnZoomReset);
			this->pnlChartConduct->Controls->Add(this->btnClearChart);
			this->pnlChartConduct->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlChartConduct->Location = System::Drawing::Point(0, 0);
			this->pnlChartConduct->Name = L"pnlChartConduct";
			this->pnlChartConduct->Size = System::Drawing::Size(244, 38);
			this->pnlChartConduct->TabIndex = 22;
			// 
			// btnChartScrollRight
			// 
			this->btnChartScrollRight->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartScrollRight->ImageIndex = 18;
			this->btnChartScrollRight->ImageList = this->imageList16x16;
			this->btnChartScrollRight->Location = System::Drawing::Point(167, 3);
			this->btnChartScrollRight->Name = L"btnChartScrollRight";
			this->btnChartScrollRight->Size = System::Drawing::Size(33, 32);
			this->btnChartScrollRight->TabIndex = 9;
			this->btnChartScrollRight->UseVisualStyleBackColor = false;
			this->btnChartScrollRight->Click += gcnew System::EventHandler(this, &MainForm::btnChartScrollRight_Click);
			// 
			// btnChartScrollLeft
			// 
			this->btnChartScrollLeft->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartScrollLeft->ImageIndex = 19;
			this->btnChartScrollLeft->ImageList = this->imageList16x16;
			this->btnChartScrollLeft->Location = System::Drawing::Point(158, 3);
			this->btnChartScrollLeft->Name = L"btnChartScrollLeft";
			this->btnChartScrollLeft->Size = System::Drawing::Size(33, 32);
			this->btnChartScrollLeft->TabIndex = 8;
			this->btnChartScrollLeft->UseVisualStyleBackColor = false;
			this->btnChartScrollLeft->Click += gcnew System::EventHandler(this, &MainForm::btnChartScrollLeft_Click);
			// 
			// btnChartScrollDown
			// 
			this->btnChartScrollDown->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartScrollDown->ImageIndex = 17;
			this->btnChartScrollDown->ImageList = this->imageList16x16;
			this->btnChartScrollDown->Location = System::Drawing::Point(144, 3);
			this->btnChartScrollDown->Name = L"btnChartScrollDown";
			this->btnChartScrollDown->Size = System::Drawing::Size(33, 32);
			this->btnChartScrollDown->TabIndex = 7;
			this->btnChartScrollDown->UseVisualStyleBackColor = false;
			this->btnChartScrollDown->Click += gcnew System::EventHandler(this, &MainForm::btnChartScrollDown_Click);
			// 
			// btnChartScrollUp
			// 
			this->btnChartScrollUp->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartScrollUp->ImageIndex = 16;
			this->btnChartScrollUp->ImageList = this->imageList16x16;
			this->btnChartScrollUp->Location = System::Drawing::Point(128, 3);
			this->btnChartScrollUp->Name = L"btnChartScrollUp";
			this->btnChartScrollUp->Size = System::Drawing::Size(33, 32);
			this->btnChartScrollUp->TabIndex = 6;
			this->btnChartScrollUp->UseVisualStyleBackColor = false;
			this->btnChartScrollUp->Click += gcnew System::EventHandler(this, &MainForm::btnChartScrollUp_Click);
			// 
			// btnChartSave
			// 
			this->btnChartSave->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartSave->ImageIndex = 15;
			this->btnChartSave->ImageList = this->imageList16x16;
			this->btnChartSave->Location = System::Drawing::Point(183, 3);
			this->btnChartSave->Name = L"btnChartSave";
			this->btnChartSave->Size = System::Drawing::Size(33, 32);
			this->btnChartSave->TabIndex = 5;
			this->btnChartSave->UseVisualStyleBackColor = false;
			this->btnChartSave->Click += gcnew System::EventHandler(this, &MainForm::btnChartSave_Click);
			// 
			// btnAutoScroll
			// 
			this->btnAutoScroll->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnAutoScroll->ImageIndex = 12;
			this->btnAutoScroll->ImageList = this->imageList16x16;
			this->btnAutoScroll->Location = System::Drawing::Point(81, 3);
			this->btnAutoScroll->Name = L"btnAutoScroll";
			this->btnAutoScroll->Size = System::Drawing::Size(33, 32);
			this->btnAutoScroll->TabIndex = 4;
			this->btnAutoScroll->UseVisualStyleBackColor = false;
			this->btnAutoScroll->Click += gcnew System::EventHandler(this, &MainForm::btnAutoScroll_Click);
			// 
			// btnChartZoomOut
			// 
			this->btnChartZoomOut->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartZoomOut->ImageIndex = 11;
			this->btnChartZoomOut->ImageList = this->imageList16x16;
			this->btnChartZoomOut->Location = System::Drawing::Point(42, 3);
			this->btnChartZoomOut->Name = L"btnChartZoomOut";
			this->btnChartZoomOut->Size = System::Drawing::Size(33, 32);
			this->btnChartZoomOut->TabIndex = 3;
			this->btnChartZoomOut->UseVisualStyleBackColor = false;
			this->btnChartZoomOut->Click += gcnew System::EventHandler(this, &MainForm::btnChartZoomOut_Click);
			// 
			// btnChartZoomIn
			// 
			this->btnChartZoomIn->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartZoomIn->ImageIndex = 10;
			this->btnChartZoomIn->ImageList = this->imageList16x16;
			this->btnChartZoomIn->Location = System::Drawing::Point(25, 3);
			this->btnChartZoomIn->Name = L"btnChartZoomIn";
			this->btnChartZoomIn->Size = System::Drawing::Size(33, 32);
			this->btnChartZoomIn->TabIndex = 2;
			this->btnChartZoomIn->UseVisualStyleBackColor = false;
			this->btnChartZoomIn->Click += gcnew System::EventHandler(this, &MainForm::btnChartZoomIn_Click);
			// 
			// btnZoomReset
			// 
			this->btnZoomReset->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnZoomReset->ImageIndex = 9;
			this->btnZoomReset->ImageList = this->imageList16x16;
			this->btnZoomReset->Location = System::Drawing::Point(3, 3);
			this->btnZoomReset->Name = L"btnZoomReset";
			this->btnZoomReset->Size = System::Drawing::Size(33, 32);
			this->btnZoomReset->TabIndex = 1;
			this->btnZoomReset->UseVisualStyleBackColor = false;
			this->btnZoomReset->Click += gcnew System::EventHandler(this, &MainForm::btnZoomReset_Click);
			// 
			// btnClearChart
			// 
			this->btnClearChart->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnClearChart->ImageIndex = 7;
			this->btnClearChart->ImageList = this->imageList16x16;
			this->btnClearChart->Location = System::Drawing::Point(206, 3);
			this->btnClearChart->Name = L"btnClearChart";
			this->btnClearChart->Size = System::Drawing::Size(33, 32);
			this->btnClearChart->TabIndex = 0;
			this->btnClearChart->UseVisualStyleBackColor = false;
			this->btnClearChart->Click += gcnew System::EventHandler(this, &MainForm::btnClearChart_Click);
			// 
			// tcMain
			// 
			this->tcMain->Appearance = System::Windows::Forms::TabAppearance::FlatButtons;
			this->tcMain->Controls->Add(this->pageMain);
			this->tcMain->Controls->Add(this->pageLight);
			this->tcMain->Controls->Add(this->pageBua);
			this->tcMain->Controls->Add(this->pageRoots);
			this->tcMain->Controls->Add(this->pageConveyer);
			this->tcMain->Controls->Add(this->pageLog);
			this->tcMain->Controls->Add(this->pageParams);
			this->tcMain->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tcMain->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tcMain->ImageList = this->imageList32x32;
			this->tcMain->ItemSize = System::Drawing::Size(96, 38);
			this->tcMain->Location = System::Drawing::Point(0, 0);
			this->tcMain->Multiline = true;
			this->tcMain->Name = L"tcMain";
			this->tcMain->SelectedIndex = 0;
			this->tcMain->Size = System::Drawing::Size(1184, 679);
			this->tcMain->TabIndex = 6;
			this->tcMain->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::tcMain_SelectedIndexChanged);
			// 
			// pageMain
			// 
			this->pageMain->Controls->Add(this->pnlMain);
			this->pageMain->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->pageMain->ImageIndex = 14;
			this->pageMain->Location = System::Drawing::Point(4, 42);
			this->pageMain->Name = L"pageMain";
			this->pageMain->Padding = System::Windows::Forms::Padding(3);
			this->pageMain->Size = System::Drawing::Size(1176, 633);
			this->pageMain->TabIndex = 0;
			this->pageMain->Text = L"Главная";
			this->pageMain->UseVisualStyleBackColor = true;
			// 
			// pnlMain
			// 
			this->pnlMain->Controls->Add(this->pnlShortInfo);
			this->pnlMain->Controls->Add(this->lblCopyrightShow);
			this->pnlMain->Controls->Add(this->lblVersion);
			this->pnlMain->Controls->Add(this->lblDescription);
			this->pnlMain->Controls->Add(this->pbxSettingsBoard);
			this->pnlMain->Controls->Add(this->pbxConveyerBoard);
			this->pnlMain->Controls->Add(this->pbxRootsBoard);
			this->pnlMain->Controls->Add(this->pbxLightBoard);
			this->pnlMain->Controls->Add(this->pbxBuaBoard);
			this->pnlMain->Controls->Add(this->pbxVtcBanner);
			this->pnlMain->Controls->Add(this->lblDate);
			this->pnlMain->Controls->Add(this->lblTime);
			this->pnlMain->Controls->Add(this->pbxMain);
			this->pnlMain->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlMain->Location = System::Drawing::Point(3, 3);
			this->pnlMain->Name = L"pnlMain";
			this->pnlMain->Size = System::Drawing::Size(1170, 627);
			this->pnlMain->TabIndex = 0;
			// 
			// pnlShortInfo
			// 
			this->pnlShortInfo->BackColor = System::Drawing::SystemColors::Control;
			this->pnlShortInfo->Controls->Add(this->lblShortCond);
			this->pnlShortInfo->Controls->Add(this->lblShortCondLabel);
			this->pnlShortInfo->Controls->Add(this->lblShortRootTemp);
			this->pnlShortInfo->Controls->Add(this->lblShortRootTempLabel);
			this->pnlShortInfo->Location = System::Drawing::Point(590, 250);
			this->pnlShortInfo->Name = L"pnlShortInfo";
			this->pnlShortInfo->Size = System::Drawing::Size(260, 149);
			this->pnlShortInfo->TabIndex = 38;
			// 
			// lblShortCond
			// 
			this->lblShortCond->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblShortCond->AutoSize = true;
			this->lblShortCond->Font = (gcnew System::Drawing::Font(L"PT Sans", 26, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblShortCond->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblShortCond->Location = System::Drawing::Point(6, 22);
			this->lblShortCond->Name = L"lblShortCond";
			this->lblShortCond->Size = System::Drawing::Size(96, 46);
			this->lblShortCond->TabIndex = 36;
			this->lblShortCond->Text = L"1250";
			// 
			// lblShortCondLabel
			// 
			this->lblShortCondLabel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblShortCondLabel->AutoSize = true;
			this->lblShortCondLabel->Font = (gcnew System::Drawing::Font(L"PT Sans Narrow", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblShortCondLabel->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblShortCondLabel->Location = System::Drawing::Point(108, 22);
			this->lblShortCondLabel->Name = L"lblShortCondLabel";
			this->lblShortCondLabel->Size = System::Drawing::Size(133, 48);
			this->lblShortCondLabel->TabIndex = 37;
			this->lblShortCondLabel->Text = L"Концентрация\r\nраствора, мкСм/см";
			this->lblShortCondLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// lblShortRootTemp
			// 
			this->lblShortRootTemp->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblShortRootTemp->AutoSize = true;
			this->lblShortRootTemp->Font = (gcnew System::Drawing::Font(L"PT Sans", 26, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblShortRootTemp->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblShortRootTemp->Location = System::Drawing::Point(6, 83);
			this->lblShortRootTemp->Name = L"lblShortRootTemp";
			this->lblShortRootTemp->Size = System::Drawing::Size(73, 46);
			this->lblShortRootTemp->TabIndex = 34;
			this->lblShortRootTemp->Text = L"25°";
			// 
			// lblShortRootTempLabel
			// 
			this->lblShortRootTempLabel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblShortRootTempLabel->AutoSize = true;
			this->lblShortRootTempLabel->Font = (gcnew System::Drawing::Font(L"PT Sans Narrow", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblShortRootTempLabel->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblShortRootTempLabel->Location = System::Drawing::Point(108, 83);
			this->lblShortRootTempLabel->Name = L"lblShortRootTempLabel";
			this->lblShortRootTempLabel->Size = System::Drawing::Size(112, 48);
			this->lblShortRootTempLabel->TabIndex = 35;
			this->lblShortRootTempLabel->Text = L"Вегетационный\r\nмодуль, °C";
			this->lblShortRootTempLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// lblCopyrightShow
			// 
			this->lblCopyrightShow->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->lblCopyrightShow->AutoSize = true;
			this->lblCopyrightShow->Location = System::Drawing::Point(878, 603);
			this->lblCopyrightShow->Name = L"lblCopyrightShow";
			this->lblCopyrightShow->Size = System::Drawing::Size(241, 13);
			this->lblCopyrightShow->TabIndex = 33;
			this->lblCopyrightShow->Text = L"Vitacycle Software © 2026 Nikolai Gurin (negurin)";
			// 
			// lblVersion
			// 
			this->lblVersion->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->lblVersion->AutoSize = true;
			this->lblVersion->Location = System::Drawing::Point(5, 603);
			this->lblVersion->Name = L"lblVersion";
			this->lblVersion->Size = System::Drawing::Size(10, 13);
			this->lblVersion->TabIndex = 32;
			this->lblVersion->Text = L"-";
			// 
			// lblDescription
			// 
			this->lblDescription->AutoSize = true;
			this->lblDescription->Font = (gcnew System::Drawing::Font(L"PT Sans", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblDescription->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblDescription->Location = System::Drawing::Point(80, 102);
			this->lblDescription->Name = L"lblDescription";
			this->lblDescription->Size = System::Drawing::Size(672, 112);
			this->lblDescription->TabIndex = 18;
			this->lblDescription->Text = resources->GetString(L"lblDescription.Text");
			// 
			// pbxSettingsBoard
			// 
			this->pbxSettingsBoard->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pbxSettingsBoard->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxSettingsBoard.Image")));
			this->pbxSettingsBoard->Location = System::Drawing::Point(590, 419);
			this->pbxSettingsBoard->Name = L"pbxSettingsBoard";
			this->pbxSettingsBoard->Size = System::Drawing::Size(260, 149);
			this->pbxSettingsBoard->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pbxSettingsBoard->TabIndex = 17;
			this->pbxSettingsBoard->TabStop = false;
			this->pbxSettingsBoard->Click += gcnew System::EventHandler(this, &MainForm::pbxSettingsBoard_Click);
			this->pbxSettingsBoard->MouseEnter += gcnew System::EventHandler(this, &MainForm::pbxSettingsBoard_MouseEnter);
			this->pbxSettingsBoard->MouseLeave += gcnew System::EventHandler(this, &MainForm::pbxSettingsBoard_MouseLeave);
			// 
			// pbxConveyerBoard
			// 
			this->pbxConveyerBoard->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pbxConveyerBoard->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxConveyerBoard.Image")));
			this->pbxConveyerBoard->Location = System::Drawing::Point(304, 419);
			this->pbxConveyerBoard->Name = L"pbxConveyerBoard";
			this->pbxConveyerBoard->Size = System::Drawing::Size(260, 149);
			this->pbxConveyerBoard->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pbxConveyerBoard->TabIndex = 16;
			this->pbxConveyerBoard->TabStop = false;
			this->pbxConveyerBoard->Click += gcnew System::EventHandler(this, &MainForm::pbxConveyerBoard_Click);
			this->pbxConveyerBoard->MouseEnter += gcnew System::EventHandler(this, &MainForm::pbxConveyerBoard_MouseEnter);
			this->pbxConveyerBoard->MouseLeave += gcnew System::EventHandler(this, &MainForm::pbxConveyerBoard_MouseLeave);
			// 
			// pbxRootsBoard
			// 
			this->pbxRootsBoard->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pbxRootsBoard->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxRootsBoard.Image")));
			this->pbxRootsBoard->Location = System::Drawing::Point(18, 419);
			this->pbxRootsBoard->Name = L"pbxRootsBoard";
			this->pbxRootsBoard->Size = System::Drawing::Size(260, 149);
			this->pbxRootsBoard->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pbxRootsBoard->TabIndex = 15;
			this->pbxRootsBoard->TabStop = false;
			this->pbxRootsBoard->Click += gcnew System::EventHandler(this, &MainForm::pbxRootsBoard_Click);
			this->pbxRootsBoard->MouseEnter += gcnew System::EventHandler(this, &MainForm::pbxRootsBoard_MouseEnter);
			this->pbxRootsBoard->MouseLeave += gcnew System::EventHandler(this, &MainForm::pbxRootsBoard_MouseLeave);
			// 
			// pbxLightBoard
			// 
			this->pbxLightBoard->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pbxLightBoard->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxLightBoard.Image")));
			this->pbxLightBoard->Location = System::Drawing::Point(304, 250);
			this->pbxLightBoard->Name = L"pbxLightBoard";
			this->pbxLightBoard->Size = System::Drawing::Size(260, 149);
			this->pbxLightBoard->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pbxLightBoard->TabIndex = 14;
			this->pbxLightBoard->TabStop = false;
			this->pbxLightBoard->Click += gcnew System::EventHandler(this, &MainForm::pbxLightBoard_Click);
			this->pbxLightBoard->MouseEnter += gcnew System::EventHandler(this, &MainForm::pbxLightBoard_MouseEnter);
			this->pbxLightBoard->MouseLeave += gcnew System::EventHandler(this, &MainForm::pbxLightBoard_MouseLeave);
			// 
			// pbxBuaBoard
			// 
			this->pbxBuaBoard->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pbxBuaBoard->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxBuaBoard.Image")));
			this->pbxBuaBoard->Location = System::Drawing::Point(18, 250);
			this->pbxBuaBoard->Name = L"pbxBuaBoard";
			this->pbxBuaBoard->Size = System::Drawing::Size(260, 149);
			this->pbxBuaBoard->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pbxBuaBoard->TabIndex = 13;
			this->pbxBuaBoard->TabStop = false;
			this->pbxBuaBoard->Click += gcnew System::EventHandler(this, &MainForm::pbxBuaBoard_Click);
			this->pbxBuaBoard->MouseEnter += gcnew System::EventHandler(this, &MainForm::pbxBuaBoard_MouseEnter);
			this->pbxBuaBoard->MouseLeave += gcnew System::EventHandler(this, &MainForm::pbxBuaBoard_MouseLeave);
			// 
			// pbxVtcBanner
			// 
			this->pbxVtcBanner->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pbxVtcBanner.Image")));
			this->pbxVtcBanner->Location = System::Drawing::Point(18, 24);
			this->pbxVtcBanner->Name = L"pbxVtcBanner";
			this->pbxVtcBanner->Size = System::Drawing::Size(602, 52);
			this->pbxVtcBanner->TabIndex = 12;
			this->pbxVtcBanner->TabStop = false;
			// 
			// lblDate
			// 
			this->lblDate->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblDate->AutoSize = true;
			this->lblDate->Font = (gcnew System::Drawing::Font(L"PT Sans", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblDate->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblDate->Location = System::Drawing::Point(901, 33);
			this->lblDate->Name = L"lblDate";
			this->lblDate->Size = System::Drawing::Size(263, 28);
			this->lblDate->TabIndex = 9;
			this->lblDate->Text = L"понедельник, 25 сентября";
			// 
			// lblTime
			// 
			this->lblTime->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblTime->AutoSize = true;
			this->lblTime->Font = (gcnew System::Drawing::Font(L"PT Sans", 32, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->lblTime->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblTime->Location = System::Drawing::Point(763, 21);
			this->lblTime->Name = L"lblTime";
			this->lblTime->Size = System::Drawing::Size(132, 56);
			this->lblTime->TabIndex = 8;
			this->lblTime->Text = L"09:45";
			// 
			// pbxMain
			// 
			this->pbxMain->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pbxMain->Location = System::Drawing::Point(0, 0);
			this->pbxMain->Name = L"pbxMain";
			this->pbxMain->Size = System::Drawing::Size(1170, 627);
			this->pbxMain->TabIndex = 0;
			this->pbxMain->TabStop = false;
			// 
			// pageLight
			// 
			this->pageLight->Controls->Add(this->gpbLightPanels);
			this->pageLight->Controls->Add(this->gpbTempMonitor);
			this->pageLight->Controls->Add(this->gpbFanControl);
			this->pageLight->Controls->Add(this->gpbLightControl);
			this->pageLight->ImageIndex = 5;
			this->pageLight->Location = System::Drawing::Point(4, 42);
			this->pageLight->Name = L"pageLight";
			this->pageLight->Padding = System::Windows::Forms::Padding(3);
			this->pageLight->Size = System::Drawing::Size(1176, 633);
			this->pageLight->TabIndex = 4;
			this->pageLight->Text = L"Свет";
			this->pageLight->UseVisualStyleBackColor = true;
			// 
			// gpbLightPanels
			// 
			this->gpbLightPanels->Controls->Add(this->lblCurrLightPlate);
			this->gpbLightPanels->Controls->Add(this->chlbLightPlates);
			this->gpbLightPanels->Controls->Add(this->chbLightPlates);
			this->gpbLightPanels->Controls->Add(this->lblLightPanel);
			this->gpbLightPanels->Location = System::Drawing::Point(6, 6);
			this->gpbLightPanels->Name = L"gpbLightPanels";
			this->gpbLightPanels->Size = System::Drawing::Size(747, 92);
			this->gpbLightPanels->TabIndex = 3;
			this->gpbLightPanels->TabStop = false;
			this->gpbLightPanels->Text = L"Светодиодные панели";
			// 
			// lblCurrLightPlate
			// 
			this->lblCurrLightPlate->AutoSize = true;
			this->lblCurrLightPlate->Location = System::Drawing::Point(106, 40);
			this->lblCurrLightPlate->Name = L"lblCurrLightPlate";
			this->lblCurrLightPlate->Size = System::Drawing::Size(42, 13);
			this->lblCurrLightPlate->TabIndex = 8;
			this->lblCurrLightPlate->Text = L"Plate N";
			// 
			// chlbLightPlates
			// 
			this->chlbLightPlates->Dock = System::Windows::Forms::DockStyle::Right;
			this->chlbLightPlates->FormattingEnabled = true;
			this->chlbLightPlates->Location = System::Drawing::Point(336, 16);
			this->chlbLightPlates->MultiColumn = true;
			this->chlbLightPlates->Name = L"chlbLightPlates";
			this->chlbLightPlates->Size = System::Drawing::Size(408, 73);
			this->chlbLightPlates->TabIndex = 11;
			this->chlbLightPlates->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::chlbLightPlates_SelectedIndexChanged);
			// 
			// chbLightPlates
			// 
			this->chbLightPlates->AutoSize = true;
			this->chbLightPlates->Location = System::Drawing::Point(197, 39);
			this->chbLightPlates->Name = L"chbLightPlates";
			this->chbLightPlates->Size = System::Drawing::Size(84, 17);
			this->chbLightPlates->TabIndex = 10;
			this->chbLightPlates->Text = L"Все панели";
			this->chbLightPlates->UseVisualStyleBackColor = true;
			this->chbLightPlates->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbLightPlates_CheckedChanged);
			// 
			// lblLightPanel
			// 
			this->lblLightPanel->AutoSize = true;
			this->lblLightPanel->Location = System::Drawing::Point(6, 40);
			this->lblLightPanel->Name = L"lblLightPanel";
			this->lblLightPanel->Size = System::Drawing::Size(94, 13);
			this->lblLightPanel->TabIndex = 0;
			this->lblLightPanel->Text = L"Текущая панель:";
			// 
			// gpbTempMonitor
			// 
			this->gpbTempMonitor->Controls->Add(this->tbTemp2);
			this->gpbTempMonitor->Controls->Add(this->tbTemp1);
			this->gpbTempMonitor->Controls->Add(this->lblTemp2);
			this->gpbTempMonitor->Controls->Add(this->lblTemp1);
			this->gpbTempMonitor->Location = System::Drawing::Point(6, 415);
			this->gpbTempMonitor->Name = L"gpbTempMonitor";
			this->gpbTempMonitor->Size = System::Drawing::Size(747, 121);
			this->gpbTempMonitor->TabIndex = 2;
			this->gpbTempMonitor->TabStop = false;
			this->gpbTempMonitor->Text = L"Контроль температуры";
			// 
			// tbTemp2
			// 
			this->tbTemp2->Cursor = System::Windows::Forms::Cursors::Default;
			this->tbTemp2->Location = System::Drawing::Point(80, 67);
			this->tbTemp2->MaxLength = 3;
			this->tbTemp2->Name = L"tbTemp2";
			this->tbTemp2->ReadOnly = true;
			this->tbTemp2->Size = System::Drawing::Size(100, 20);
			this->tbTemp2->TabIndex = 14;
			this->tbTemp2->TabStop = false;
			this->tbTemp2->Text = L"0";
			// 
			// tbTemp1
			// 
			this->tbTemp1->Cursor = System::Windows::Forms::Cursors::Default;
			this->tbTemp1->Location = System::Drawing::Point(80, 32);
			this->tbTemp1->MaxLength = 3;
			this->tbTemp1->Name = L"tbTemp1";
			this->tbTemp1->ReadOnly = true;
			this->tbTemp1->Size = System::Drawing::Size(100, 20);
			this->tbTemp1->TabIndex = 13;
			this->tbTemp1->TabStop = false;
			this->tbTemp1->Text = L"0";
			// 
			// lblTemp2
			// 
			this->lblTemp2->AutoSize = true;
			this->lblTemp2->Location = System::Drawing::Point(6, 70);
			this->lblTemp2->Name = L"lblTemp2";
			this->lblTemp2->Size = System::Drawing::Size(53, 13);
			this->lblTemp2->TabIndex = 3;
			this->lblTemp2->Text = L"Датчик 2";
			// 
			// lblTemp1
			// 
			this->lblTemp1->AutoSize = true;
			this->lblTemp1->Location = System::Drawing::Point(6, 35);
			this->lblTemp1->Name = L"lblTemp1";
			this->lblTemp1->Size = System::Drawing::Size(53, 13);
			this->lblTemp1->TabIndex = 2;
			this->lblTemp1->Text = L"Датчик 1";
			// 
			// gpbFanControl
			// 
			this->gpbFanControl->Controls->Add(this->tbFanBlowRaw);
			this->gpbFanControl->Controls->Add(this->btnFanEnable);
			this->gpbFanControl->Controls->Add(this->tbFanBlow);
			this->gpbFanControl->Controls->Add(this->trbFanBlow);
			this->gpbFanControl->Controls->Add(this->lblFan);
			this->gpbFanControl->Location = System::Drawing::Point(6, 311);
			this->gpbFanControl->Name = L"gpbFanControl";
			this->gpbFanControl->Size = System::Drawing::Size(747, 98);
			this->gpbFanControl->TabIndex = 1;
			this->gpbFanControl->TabStop = false;
			this->gpbFanControl->Text = L"Охлаждение";
			// 
			// tbFanBlowRaw
			// 
			this->tbFanBlowRaw->Cursor = System::Windows::Forms::Cursors::Default;
			this->tbFanBlowRaw->Location = System::Drawing::Point(508, 19);
			this->tbFanBlowRaw->MaxLength = 3;
			this->tbFanBlowRaw->Name = L"tbFanBlowRaw";
			this->tbFanBlowRaw->ReadOnly = true;
			this->tbFanBlowRaw->Size = System::Drawing::Size(100, 20);
			this->tbFanBlowRaw->TabIndex = 0;
			this->tbFanBlowRaw->TabStop = false;
			this->tbFanBlowRaw->Text = L"0";
			// 
			// btnFanEnable
			// 
			this->btnFanEnable->Location = System::Drawing::Point(427, 18);
			this->btnFanEnable->Name = L"btnFanEnable";
			this->btnFanEnable->Size = System::Drawing::Size(75, 30);
			this->btnFanEnable->TabIndex = 9;
			this->btnFanEnable->Text = L"Вкл/Выкл";
			this->btnFanEnable->UseVisualStyleBackColor = true;
			this->btnFanEnable->Click += gcnew System::EventHandler(this, &MainForm::btnFanEnable_Click);
			// 
			// tbFanBlow
			// 
			this->tbFanBlow->Location = System::Drawing::Point(321, 19);
			this->tbFanBlow->MaxLength = 3;
			this->tbFanBlow->Name = L"tbFanBlow";
			this->tbFanBlow->Size = System::Drawing::Size(100, 20);
			this->tbFanBlow->TabIndex = 3;
			this->tbFanBlow->Text = L"0";
			this->tbFanBlow->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &MainForm::tbFanBlow_KeyUp);
			// 
			// trbFanBlow
			// 
			this->trbFanBlow->Location = System::Drawing::Point(90, 19);
			this->trbFanBlow->Maximum = 100;
			this->trbFanBlow->Minimum = 1;
			this->trbFanBlow->Name = L"trbFanBlow";
			this->trbFanBlow->Size = System::Drawing::Size(225, 45);
			this->trbFanBlow->TabIndex = 6;
			this->trbFanBlow->Value = 1;
			this->trbFanBlow->ValueChanged += gcnew System::EventHandler(this, &MainForm::trbFanBlow_ValueChanged);
			// 
			// lblFan
			// 
			this->lblFan->AutoSize = true;
			this->lblFan->Location = System::Drawing::Point(6, 35);
			this->lblFan->Name = L"lblFan";
			this->lblFan->Size = System::Drawing::Size(66, 13);
			this->lblFan->TabIndex = 1;
			this->lblFan->Text = L"Вентилятор";
			// 
			// gpbLightControl
			// 
			this->gpbLightControl->Controls->Add(this->tbRedLightRaw);
			this->gpbLightControl->Controls->Add(this->tbWhiteLightRaw);
			this->gpbLightControl->Controls->Add(this->btnRedEnable);
			this->gpbLightControl->Controls->Add(this->btnWhiteEnable);
			this->gpbLightControl->Controls->Add(this->tbRedLight);
			this->gpbLightControl->Controls->Add(this->trbRedLight);
			this->gpbLightControl->Controls->Add(this->tbWhiteLight);
			this->gpbLightControl->Controls->Add(this->trbWhiteLight);
			this->gpbLightControl->Controls->Add(this->label2);
			this->gpbLightControl->Controls->Add(this->label1);
			this->gpbLightControl->Location = System::Drawing::Point(6, 145);
			this->gpbLightControl->Name = L"gpbLightControl";
			this->gpbLightControl->Size = System::Drawing::Size(747, 160);
			this->gpbLightControl->TabIndex = 0;
			this->gpbLightControl->TabStop = false;
			this->gpbLightControl->Text = L"Управление светом";
			// 
			// tbRedLightRaw
			// 
			this->tbRedLightRaw->Cursor = System::Windows::Forms::Cursors::Default;
			this->tbRedLightRaw->Location = System::Drawing::Point(508, 80);
			this->tbRedLightRaw->MaxLength = 3;
			this->tbRedLightRaw->Name = L"tbRedLightRaw";
			this->tbRedLightRaw->ReadOnly = true;
			this->tbRedLightRaw->Size = System::Drawing::Size(100, 20);
			this->tbRedLightRaw->TabIndex = 0;
			this->tbRedLightRaw->TabStop = false;
			this->tbRedLightRaw->Text = L"0";
			// 
			// tbWhiteLightRaw
			// 
			this->tbWhiteLightRaw->Cursor = System::Windows::Forms::Cursors::Default;
			this->tbWhiteLightRaw->Location = System::Drawing::Point(508, 19);
			this->tbWhiteLightRaw->MaxLength = 3;
			this->tbWhiteLightRaw->Name = L"tbWhiteLightRaw";
			this->tbWhiteLightRaw->ReadOnly = true;
			this->tbWhiteLightRaw->Size = System::Drawing::Size(100, 20);
			this->tbWhiteLightRaw->TabIndex = 0;
			this->tbWhiteLightRaw->TabStop = false;
			this->tbWhiteLightRaw->Text = L"0";
			// 
			// btnRedEnable
			// 
			this->btnRedEnable->Location = System::Drawing::Point(427, 79);
			this->btnRedEnable->Name = L"btnRedEnable";
			this->btnRedEnable->Size = System::Drawing::Size(75, 30);
			this->btnRedEnable->TabIndex = 8;
			this->btnRedEnable->Text = L"Вкл/Выкл";
			this->btnRedEnable->UseVisualStyleBackColor = true;
			this->btnRedEnable->Click += gcnew System::EventHandler(this, &MainForm::btnRedEnable_Click);
			// 
			// btnWhiteEnable
			// 
			this->btnWhiteEnable->Location = System::Drawing::Point(427, 18);
			this->btnWhiteEnable->Name = L"btnWhiteEnable";
			this->btnWhiteEnable->Size = System::Drawing::Size(75, 30);
			this->btnWhiteEnable->TabIndex = 7;
			this->btnWhiteEnable->Text = L"Вкл/Выкл";
			this->btnWhiteEnable->UseVisualStyleBackColor = true;
			this->btnWhiteEnable->Click += gcnew System::EventHandler(this, &MainForm::btnWhiteEnable_Click);
			// 
			// tbRedLight
			// 
			this->tbRedLight->Location = System::Drawing::Point(321, 80);
			this->tbRedLight->MaxLength = 3;
			this->tbRedLight->Name = L"tbRedLight";
			this->tbRedLight->Size = System::Drawing::Size(100, 20);
			this->tbRedLight->TabIndex = 2;
			this->tbRedLight->Text = L"0";
			this->tbRedLight->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &MainForm::tbRedLight_KeyUp);
			// 
			// trbRedLight
			// 
			this->trbRedLight->Location = System::Drawing::Point(90, 80);
			this->trbRedLight->Maximum = 100;
			this->trbRedLight->Minimum = 1;
			this->trbRedLight->Name = L"trbRedLight";
			this->trbRedLight->Size = System::Drawing::Size(225, 45);
			this->trbRedLight->TabIndex = 5;
			this->trbRedLight->Value = 1;
			this->trbRedLight->ValueChanged += gcnew System::EventHandler(this, &MainForm::trbRedLight_ValueChanged);
			// 
			// tbWhiteLight
			// 
			this->tbWhiteLight->Location = System::Drawing::Point(321, 19);
			this->tbWhiteLight->MaxLength = 3;
			this->tbWhiteLight->Name = L"tbWhiteLight";
			this->tbWhiteLight->Size = System::Drawing::Size(100, 20);
			this->tbWhiteLight->TabIndex = 1;
			this->tbWhiteLight->Text = L"0";
			this->tbWhiteLight->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &MainForm::tbWhiteLight_KeyUp);
			// 
			// trbWhiteLight
			// 
			this->trbWhiteLight->Location = System::Drawing::Point(90, 19);
			this->trbWhiteLight->Maximum = 100;
			this->trbWhiteLight->Minimum = 1;
			this->trbWhiteLight->Name = L"trbWhiteLight";
			this->trbWhiteLight->Size = System::Drawing::Size(225, 45);
			this->trbWhiteLight->TabIndex = 4;
			this->trbWhiteLight->Value = 1;
			this->trbWhiteLight->ValueChanged += gcnew System::EventHandler(this, &MainForm::trbWhiteLight_ValueChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(6, 96);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(78, 13);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Красный свет";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(6, 35);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(66, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Белый свет";
			// 
			// pageBua
			// 
			this->pageBua->Controls->Add(this->panel4);
			this->pageBua->Controls->Add(this->panel3);
			this->pageBua->Controls->Add(this->panel2);
			this->pageBua->ImageIndex = 4;
			this->pageBua->Location = System::Drawing::Point(4, 42);
			this->pageBua->Name = L"pageBua";
			this->pageBua->Padding = System::Windows::Forms::Padding(3);
			this->pageBua->Size = System::Drawing::Size(1176, 633);
			this->pageBua->TabIndex = 1;
			this->pageBua->Text = L"БУА";
			this->pageBua->UseVisualStyleBackColor = true;
			// 
			// panel4
			// 
			this->panel4->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->panel4->Controls->Add(this->gpbMakeWaterParams);
			this->panel4->Controls->Add(this->gpbBuaParams);
			this->panel4->Location = System::Drawing::Point(3, 532);
			this->panel4->Name = L"panel4";
			this->panel4->Size = System::Drawing::Size(920, 78);
			this->panel4->TabIndex = 22;
			// 
			// gpbMakeWaterParams
			// 
			this->gpbMakeWaterParams->Controls->Add(this->lblDataPoint);
			this->gpbMakeWaterParams->Controls->Add(this->nudDelayImpl);
			this->gpbMakeWaterParams->Controls->Add(this->lblDelayImps);
			this->gpbMakeWaterParams->Controls->Add(this->btnThresholdApply);
			this->gpbMakeWaterParams->Controls->Add(this->nudLoThreshold);
			this->gpbMakeWaterParams->Controls->Add(this->nudHiThreshold);
			this->gpbMakeWaterParams->Controls->Add(this->lblLoThreshold);
			this->gpbMakeWaterParams->Controls->Add(this->lblHiThreshold);
			this->gpbMakeWaterParams->Dock = System::Windows::Forms::DockStyle::Left;
			this->gpbMakeWaterParams->Location = System::Drawing::Point(230, 0);
			this->gpbMakeWaterParams->Name = L"gpbMakeWaterParams";
			this->gpbMakeWaterParams->Size = System::Drawing::Size(690, 78);
			this->gpbMakeWaterParams->TabIndex = 17;
			this->gpbMakeWaterParams->TabStop = false;
			this->gpbMakeWaterParams->Text = L"Параметры автоматического приготовления раствора";
			// 
			// lblDataPoint
			// 
			this->lblDataPoint->AutoSize = true;
			this->lblDataPoint->Location = System::Drawing::Point(313, 50);
			this->lblDataPoint->Name = L"lblDataPoint";
			this->lblDataPoint->Size = System::Drawing::Size(10, 13);
			this->lblDataPoint->TabIndex = 20;
			this->lblDataPoint->Text = L"-";
			// 
			// nudDelayImpl
			// 
			this->nudDelayImpl->Location = System::Drawing::Point(439, 19);
			this->nudDelayImpl->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100000, 0, 0, 0 });
			this->nudDelayImpl->Name = L"nudDelayImpl";
			this->nudDelayImpl->Size = System::Drawing::Size(121, 20);
			this->nudDelayImpl->TabIndex = 23;
			this->nudDelayImpl->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			// 
			// lblDelayImps
			// 
			this->lblDelayImps->AutoSize = true;
			this->lblDelayImps->Location = System::Drawing::Point(313, 21);
			this->lblDelayImps->Name = L"lblDelayImps";
			this->lblDelayImps->Size = System::Drawing::Size(120, 13);
			this->lblDelayImps->TabIndex = 22;
			this->lblDelayImps->Text = L"Задержка между имп.";
			// 
			// btnThresholdApply
			// 
			this->btnThresholdApply->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnThresholdApply->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnThresholdApply->ImageIndex = 11;
			this->btnThresholdApply->Location = System::Drawing::Point(590, 19);
			this->btnThresholdApply->Name = L"btnThresholdApply";
			this->btnThresholdApply->Size = System::Drawing::Size(76, 41);
			this->btnThresholdApply->TabIndex = 20;
			this->btnThresholdApply->Text = L"Применить";
			this->btnThresholdApply->UseVisualStyleBackColor = true;
			this->btnThresholdApply->Click += gcnew System::EventHandler(this, &MainForm::btnThresholdApply_Click);
			// 
			// nudLoThreshold
			// 
			this->nudLoThreshold->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
			this->nudLoThreshold->Location = System::Drawing::Point(151, 43);
			this->nudLoThreshold->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100000, 0, 0, 0 });
			this->nudLoThreshold->Name = L"nudLoThreshold";
			this->nudLoThreshold->Size = System::Drawing::Size(121, 20);
			this->nudLoThreshold->TabIndex = 19;
			this->nudLoThreshold->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 750, 0, 0, 0 });
			// 
			// nudHiThreshold
			// 
			this->nudHiThreshold->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
			this->nudHiThreshold->Location = System::Drawing::Point(151, 19);
			this->nudHiThreshold->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100000, 0, 0, 0 });
			this->nudHiThreshold->Name = L"nudHiThreshold";
			this->nudHiThreshold->Size = System::Drawing::Size(121, 20);
			this->nudHiThreshold->TabIndex = 17;
			this->nudHiThreshold->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 755, 0, 0, 0 });
			// 
			// lblLoThreshold
			// 
			this->lblLoThreshold->AutoSize = true;
			this->lblLoThreshold->Location = System::Drawing::Point(8, 45);
			this->lblLoThreshold->Name = L"lblLoThreshold";
			this->lblLoThreshold->Size = System::Drawing::Size(137, 13);
			this->lblLoThreshold->TabIndex = 18;
			this->lblLoThreshold->Text = L"Нижняя граница кондукт.";
			// 
			// lblHiThreshold
			// 
			this->lblHiThreshold->AutoSize = true;
			this->lblHiThreshold->Location = System::Drawing::Point(6, 21);
			this->lblHiThreshold->Name = L"lblHiThreshold";
			this->lblHiThreshold->Size = System::Drawing::Size(139, 13);
			this->lblHiThreshold->TabIndex = 16;
			this->lblHiThreshold->Text = L"Верхняя граница кондукт.";
			// 
			// gpbBuaParams
			// 
			this->gpbBuaParams->Controls->Add(this->chbN3ImpMode);
			this->gpbBuaParams->Dock = System::Windows::Forms::DockStyle::Left;
			this->gpbBuaParams->Location = System::Drawing::Point(0, 0);
			this->gpbBuaParams->Name = L"gpbBuaParams";
			this->gpbBuaParams->Size = System::Drawing::Size(230, 78);
			this->gpbBuaParams->TabIndex = 18;
			this->gpbBuaParams->TabStop = false;
			this->gpbBuaParams->Text = L"Параметры БУА";
			// 
			// chbN3ImpMode
			// 
			this->chbN3ImpMode->AutoSize = true;
			this->chbN3ImpMode->Location = System::Drawing::Point(7, 20);
			this->chbN3ImpMode->Name = L"chbN3ImpMode";
			this->chbN3ImpMode->Size = System::Drawing::Size(184, 17);
			this->chbN3ImpMode->TabIndex = 0;
			this->chbN3ImpMode->Text = L"Импульсный режим насоса N3";
			this->chbN3ImpMode->UseVisualStyleBackColor = true;
			this->chbN3ImpMode->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbN3ImpMode_CheckedChanged);
			// 
			// panel3
			// 
			this->panel3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->panel3->Controls->Add(this->lblTank2Status);
			this->panel3->Controls->Add(this->lblTank1Status);
			this->panel3->Controls->Add(this->lblConductometerPu);
			this->panel3->Controls->Add(this->tbxConductometerPu);
			this->panel3->Controls->Add(this->btnMixWater);
			this->panel3->Controls->Add(this->label3);
			this->panel3->Controls->Add(this->lblBuaTitle);
			this->panel3->Controls->Add(this->tbxConductometer);
			this->panel3->Controls->Add(this->tbxPressure2);
			this->panel3->Controls->Add(this->Valve1);
			this->panel3->Controls->Add(this->tbxPressure1);
			this->panel3->Controls->Add(this->Valve2);
			this->panel3->Controls->Add(this->Pump5);
			this->panel3->Controls->Add(this->Valve3);
			this->panel3->Controls->Add(this->Pump4);
			this->panel3->Controls->Add(this->Valve4);
			this->panel3->Controls->Add(this->Pump3);
			this->panel3->Controls->Add(this->Pump1);
			this->panel3->Controls->Add(this->Pump2);
			this->panel3->Controls->Add(this->pictureBox2);
			this->panel3->Location = System::Drawing::Point(3, 3);
			this->panel3->MinimumSize = System::Drawing::Size(920, 0);
			this->panel3->Name = L"panel3";
			this->panel3->Size = System::Drawing::Size(920, 443);
			this->panel3->TabIndex = 21;
			// 
			// lblTank2Status
			// 
			this->lblTank2Status->AutoSize = true;
			this->lblTank2Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblTank2Status->Location = System::Drawing::Point(619, 420);
			this->lblTank2Status->Name = L"lblTank2Status";
			this->lblTank2Status->Size = System::Drawing::Size(10, 13);
			this->lblTank2Status->TabIndex = 21;
			this->lblTank2Status->Text = L"-";
			// 
			// lblTank1Status
			// 
			this->lblTank1Status->AutoSize = true;
			this->lblTank1Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblTank1Status->Location = System::Drawing::Point(619, 5);
			this->lblTank1Status->Name = L"lblTank1Status";
			this->lblTank1Status->Size = System::Drawing::Size(10, 13);
			this->lblTank1Status->TabIndex = 20;
			this->lblTank1Status->Text = L"-";
			// 
			// lblConductometerPu
			// 
			this->lblConductometerPu->AutoSize = true;
			this->lblConductometerPu->Location = System::Drawing::Point(18, 66);
			this->lblConductometerPu->Name = L"lblConductometerPu";
			this->lblConductometerPu->Size = System::Drawing::Size(183, 13);
			this->lblConductometerPu->TabIndex = 19;
			this->lblConductometerPu->Text = L"Концентрация раствора, мкСм/см";
			// 
			// tbxConductometerPu
			// 
			this->tbxConductometerPu->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxConductometerPu->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxConductometerPu->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxConductometerPu->Location = System::Drawing::Point(232, 66);
			this->tbxConductometerPu->Name = L"tbxConductometerPu";
			this->tbxConductometerPu->ReadOnly = true;
			this->tbxConductometerPu->Size = System::Drawing::Size(100, 23);
			this->tbxConductometerPu->TabIndex = 18;
			this->tbxConductometerPu->Text = L"0";
			// 
			// btnMixWater
			// 
			this->btnMixWater->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnMixWater->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnMixWater->ImageIndex = 11;
			this->btnMixWater->ImageList = this->imageList32x32;
			this->btnMixWater->Location = System::Drawing::Point(12, 348);
			this->btnMixWater->Name = L"btnMixWater";
			this->btnMixWater->Size = System::Drawing::Size(97, 41);
			this->btnMixWater->TabIndex = 17;
			this->btnMixWater->Text = L"Включить";
			this->btnMixWater->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->btnMixWater->UseVisualStyleBackColor = true;
			this->btnMixWater->Click += gcnew System::EventHandler(this, &MainForm::btnMixWater_Click);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(18, 306);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(91, 39);
			this->label3->TabIndex = 16;
			this->label3->Text = L"Автоматическое\r\nприготовление\r\nраствора";
			// 
			// pageRoots
			// 
			this->pageRoots->Controls->Add(this->btnRootsReset);
			this->pageRoots->Controls->Add(this->pnlAirFilter);
			this->pageRoots->Controls->Add(this->tbxRootsHumidity);
			this->pageRoots->Controls->Add(this->lblRootsHumidity);
			this->pageRoots->Controls->Add(this->lblRootsDataPointCount);
			this->pageRoots->Controls->Add(this->lblRootsTemperature);
			this->pageRoots->Controls->Add(this->tbxRootsTemperature);
			this->pageRoots->Controls->Add(this->tbxRootsPosition);
			this->pageRoots->Controls->Add(this->lblRootsPosition);
			this->pageRoots->Controls->Add(this->panel1);
			this->pageRoots->Controls->Add(this->lblRootsTitle);
			this->pageRoots->Controls->Add(this->tbxRootPS6);
			this->pageRoots->Controls->Add(this->tbxRootPS5);
			this->pageRoots->Controls->Add(this->tbxRootPS4);
			this->pageRoots->Controls->Add(this->tbxRootPS3);
			this->pageRoots->Controls->Add(this->tbxRootPS2);
			this->pageRoots->Controls->Add(this->tbxRootPS1);
			this->pageRoots->Controls->Add(this->btnRootPump6);
			this->pageRoots->Controls->Add(this->btnRootValve6);
			this->pageRoots->Controls->Add(this->btnRootPump5);
			this->pageRoots->Controls->Add(this->btnRootPump4);
			this->pageRoots->Controls->Add(this->btnRootPump3);
			this->pageRoots->Controls->Add(this->btnRootPump2);
			this->pageRoots->Controls->Add(this->btnRootValve5);
			this->pageRoots->Controls->Add(this->btnRootValve4);
			this->pageRoots->Controls->Add(this->btnRootValve3);
			this->pageRoots->Controls->Add(this->btnRootValve2);
			this->pageRoots->Controls->Add(this->btnRootPump1);
			this->pageRoots->Controls->Add(this->btnRootValve1);
			this->pageRoots->Controls->Add(this->pictureBox1);
			this->pageRoots->ImageIndex = 6;
			this->pageRoots->Location = System::Drawing::Point(4, 42);
			this->pageRoots->Name = L"pageRoots";
			this->pageRoots->Size = System::Drawing::Size(1176, 633);
			this->pageRoots->TabIndex = 5;
			this->pageRoots->Text = L"БКМ";
			this->pageRoots->UseVisualStyleBackColor = true;
			// 
			// btnRootsReset
			// 
			this->btnRootsReset->Location = System::Drawing::Point(256, 511);
			this->btnRootsReset->Name = L"btnRootsReset";
			this->btnRootsReset->Size = System::Drawing::Size(44, 25);
			this->btnRootsReset->TabIndex = 45;
			this->btnRootsReset->Text = L"Reset";
			this->btnRootsReset->UseVisualStyleBackColor = true;
			this->btnRootsReset->Click += gcnew System::EventHandler(this, &MainForm::btnRootsReset_Click);
			// 
			// pnlAirFilter
			// 
			this->pnlAirFilter->BackColor = System::Drawing::SystemColors::ControlLight;
			this->pnlAirFilter->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pnlAirFilter->Controls->Add(this->btnAirFilterFanBlower);
			this->pnlAirFilter->Controls->Add(this->lblFanBlowEnable);
			this->pnlAirFilter->Controls->Add(this->lblAirFilterTitle);
			this->pnlAirFilter->Controls->Add(this->tbxAirFilterTemperature);
			this->pnlAirFilter->Controls->Add(this->lblAirFilterTemperature);
			this->pnlAirFilter->Controls->Add(this->tbxAirFilterHumidity);
			this->pnlAirFilter->Controls->Add(this->lblAirFilterHumidity);
			this->pnlAirFilter->Location = System::Drawing::Point(397, 511);
			this->pnlAirFilter->Name = L"pnlAirFilter";
			this->pnlAirFilter->Size = System::Drawing::Size(448, 120);
			this->pnlAirFilter->TabIndex = 44;
			// 
			// btnAirFilterFanBlower
			// 
			this->btnAirFilterFanBlower->Location = System::Drawing::Point(19, 75);
			this->btnAirFilterFanBlower->Name = L"btnAirFilterFanBlower";
			this->btnAirFilterFanBlower->Size = System::Drawing::Size(80, 30);
			this->btnAirFilterFanBlower->TabIndex = 42;
			this->btnAirFilterFanBlower->Text = L"Вкл/Выкл";
			this->btnAirFilterFanBlower->UseVisualStyleBackColor = true;
			this->btnAirFilterFanBlower->Click += gcnew System::EventHandler(this, &MainForm::btnFanBlowEnable_Click);
			// 
			// lblFanBlowEnable
			// 
			this->lblFanBlowEnable->AutoSize = true;
			this->lblFanBlowEnable->Location = System::Drawing::Point(16, 51);
			this->lblFanBlowEnable->Name = L"lblFanBlowEnable";
			this->lblFanBlowEnable->Size = System::Drawing::Size(77, 13);
			this->lblFanBlowEnable->TabIndex = 40;
			this->lblFanBlowEnable->Text = L"Воздуходувка";
			// 
			// lblAirFilterTitle
			// 
			this->lblAirFilterTitle->AutoSize = true;
			this->lblAirFilterTitle->Location = System::Drawing::Point(16, 11);
			this->lblAirFilterTitle->Name = L"lblAirFilterTitle";
			this->lblAirFilterTitle->Size = System::Drawing::Size(105, 13);
			this->lblAirFilterTitle->TabIndex = 39;
			this->lblAirFilterTitle->Text = L"Воздушный фильтр";
			// 
			// tbxAirFilterTemperature
			// 
			this->tbxAirFilterTemperature->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxAirFilterTemperature->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->tbxAirFilterTemperature->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxAirFilterTemperature->Location = System::Drawing::Point(330, 11);
			this->tbxAirFilterTemperature->Name = L"tbxAirFilterTemperature";
			this->tbxAirFilterTemperature->ReadOnly = true;
			this->tbxAirFilterTemperature->Size = System::Drawing::Size(100, 23);
			this->tbxAirFilterTemperature->TabIndex = 36;
			this->tbxAirFilterTemperature->Text = L"0";
			// 
			// lblAirFilterTemperature
			// 
			this->lblAirFilterTemperature->AutoSize = true;
			this->lblAirFilterTemperature->Location = System::Drawing::Point(223, 11);
			this->lblAirFilterTemperature->Name = L"lblAirFilterTemperature";
			this->lblAirFilterTemperature->Size = System::Drawing::Size(91, 13);
			this->lblAirFilterTemperature->TabIndex = 34;
			this->lblAirFilterTemperature->Text = L"Температура, °C";
			// 
			// tbxAirFilterHumidity
			// 
			this->tbxAirFilterHumidity->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxAirFilterHumidity->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxAirFilterHumidity->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxAirFilterHumidity->Location = System::Drawing::Point(330, 40);
			this->tbxAirFilterHumidity->Name = L"tbxAirFilterHumidity";
			this->tbxAirFilterHumidity->ReadOnly = true;
			this->tbxAirFilterHumidity->Size = System::Drawing::Size(100, 23);
			this->tbxAirFilterHumidity->TabIndex = 37;
			this->tbxAirFilterHumidity->Text = L"0";
			// 
			// lblAirFilterHumidity
			// 
			this->lblAirFilterHumidity->AutoSize = true;
			this->lblAirFilterHumidity->Location = System::Drawing::Point(221, 40);
			this->lblAirFilterHumidity->Name = L"lblAirFilterHumidity";
			this->lblAirFilterHumidity->Size = System::Drawing::Size(93, 13);
			this->lblAirFilterHumidity->TabIndex = 35;
			this->lblAirFilterHumidity->Text = L"Влажность, %RH";
			// 
			// tbxRootsHumidity
			// 
			this->tbxRootsHumidity->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootsHumidity->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootsHumidity->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootsHumidity->Location = System::Drawing::Point(728, 20);
			this->tbxRootsHumidity->Name = L"tbxRootsHumidity";
			this->tbxRootsHumidity->ReadOnly = true;
			this->tbxRootsHumidity->Size = System::Drawing::Size(100, 23);
			this->tbxRootsHumidity->TabIndex = 43;
			this->tbxRootsHumidity->Text = L"0";
			// 
			// lblRootsHumidity
			// 
			this->lblRootsHumidity->AutoSize = true;
			this->lblRootsHumidity->Location = System::Drawing::Point(619, 20);
			this->lblRootsHumidity->Name = L"lblRootsHumidity";
			this->lblRootsHumidity->Size = System::Drawing::Size(93, 13);
			this->lblRootsHumidity->TabIndex = 41;
			this->lblRootsHumidity->Text = L"Влажность, %RH";
			// 
			// lblRootsDataPointCount
			// 
			this->lblRootsDataPointCount->AutoSize = true;
			this->lblRootsDataPointCount->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->lblRootsDataPointCount->Location = System::Drawing::Point(0, 620);
			this->lblRootsDataPointCount->Name = L"lblRootsDataPointCount";
			this->lblRootsDataPointCount->Size = System::Drawing::Size(10, 13);
			this->lblRootsDataPointCount->TabIndex = 38;
			this->lblRootsDataPointCount->Text = L"-";
			// 
			// lblRootsTemperature
			// 
			this->lblRootsTemperature->AutoSize = true;
			this->lblRootsTemperature->Location = System::Drawing::Point(332, 20);
			this->lblRootsTemperature->Name = L"lblRootsTemperature";
			this->lblRootsTemperature->Size = System::Drawing::Size(91, 13);
			this->lblRootsTemperature->TabIndex = 40;
			this->lblRootsTemperature->Text = L"Температура, °C";
			// 
			// tbxRootsTemperature
			// 
			this->tbxRootsTemperature->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootsTemperature->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootsTemperature->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootsTemperature->Location = System::Drawing::Point(439, 20);
			this->tbxRootsTemperature->Name = L"tbxRootsTemperature";
			this->tbxRootsTemperature->ReadOnly = true;
			this->tbxRootsTemperature->Size = System::Drawing::Size(100, 23);
			this->tbxRootsTemperature->TabIndex = 42;
			this->tbxRootsTemperature->Text = L"0";
			// 
			// tbxRootsPosition
			// 
			this->tbxRootsPosition->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootsPosition->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootsPosition->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootsPosition->Location = System::Drawing::Point(150, 512);
			this->tbxRootsPosition->Name = L"tbxRootsPosition";
			this->tbxRootsPosition->ReadOnly = true;
			this->tbxRootsPosition->Size = System::Drawing::Size(100, 23);
			this->tbxRootsPosition->TabIndex = 33;
			this->tbxRootsPosition->Text = L"0";
			// 
			// lblRootsPosition
			// 
			this->lblRootsPosition->AutoSize = true;
			this->lblRootsPosition->Location = System::Drawing::Point(33, 511);
			this->lblRootsPosition->Name = L"lblRootsPosition";
			this->lblRootsPosition->Size = System::Drawing::Size(80, 13);
			this->lblRootsPosition->TabIndex = 31;
			this->lblRootsPosition->Text = L"Позиция БКМ:";
			// 
			// panel1
			// 
			this->panel1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->panel1->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
			this->panel1->Controls->Add(this->splitter4);
			this->panel1->Controls->Add(this->chartAirFilter);
			this->panel1->Controls->Add(this->pnlAirFilterChartButtons);
			this->panel1->Controls->Add(this->splitter3);
			this->panel1->Controls->Add(this->chartRootsPress);
			this->panel1->Controls->Add(this->pnlRootsPressChart);
			this->panel1->Location = System::Drawing::Point(908, 3);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(265, 627);
			this->panel1->TabIndex = 30;
			// 
			// splitter4
			// 
			this->splitter4->BackColor = System::Drawing::SystemColors::ControlLight;
			this->splitter4->Dock = System::Windows::Forms::DockStyle::Top;
			this->splitter4->Location = System::Drawing::Point(0, 591);
			this->splitter4->Name = L"splitter4";
			this->splitter4->Size = System::Drawing::Size(265, 3);
			this->splitter4->TabIndex = 32;
			this->splitter4->TabStop = false;
			// 
			// chartAirFilter
			// 
			this->chartAirFilter->BackColor = System::Drawing::Color::Transparent;
			chartArea7->AxisX->LabelStyle->Format = L"F0";
			chartArea7->AxisX->MajorGrid->Interval = 0;
			chartArea7->AxisX->MinorGrid->LineColor = System::Drawing::Color::Transparent;
			chartArea7->AxisX->ScaleView->SmallScrollMinSize = 0;
			chartArea7->AxisY->InterlacedColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(224)),
				static_cast<System::Int32>(static_cast<System::Byte>(224)), static_cast<System::Int32>(static_cast<System::Byte>(224)));
			chartArea7->AxisY->IntervalAutoMode = System::Windows::Forms::DataVisualization::Charting::IntervalAutoMode::VariableCount;
			chartArea7->AxisY->IsInterlaced = true;
			chartArea7->AxisY->LabelAutoFitMaxFontSize = 12;
			chartArea7->AxisY->LabelStyle->Format = L"F0";
			chartArea7->AxisY->MinorGrid->Enabled = true;
			chartArea7->AxisY->MinorGrid->LineColor = System::Drawing::Color::Silver;
			chartArea7->AxisY->MinorTickMark->Enabled = true;
			chartArea7->AxisY->MinorTickMark->LineColor = System::Drawing::Color::Silver;
			chartArea7->AxisY->Title = L"Значение";
			chartArea7->AxisY->TitleFont = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			chartArea7->CursorX->Interval = 0;
			chartArea7->CursorX->IsUserEnabled = true;
			chartArea7->CursorX->IsUserSelectionEnabled = true;
			chartArea7->CursorY->Interval = 0;
			chartArea7->CursorY->IsUserEnabled = true;
			chartArea7->CursorY->IsUserSelectionEnabled = true;
			chartArea7->Name = L"ChartAirFilter";
			this->chartAirFilter->ChartAreas->Add(chartArea7);
			this->chartAirFilter->Dock = System::Windows::Forms::DockStyle::Top;
			legend7->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
			legend7->Name = L"Legend1";
			this->chartAirFilter->Legends->Add(legend7);
			this->chartAirFilter->Location = System::Drawing::Point(0, 335);
			this->chartAirFilter->MinimumSize = System::Drawing::Size(0, 256);
			this->chartAirFilter->Name = L"chartAirFilter";
			series23->BorderWidth = 3;
			series23->ChartArea = L"ChartAirFilter";
			series23->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series23->Color = System::Drawing::Color::Tomato;
			series23->LabelBorderWidth = 2;
			series23->Legend = L"Legend1";
			series23->LegendText = L"Температура ВМ, °C";
			series23->Name = L"AirFilterSeries1";
			series23->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series24->BorderWidth = 3;
			series24->ChartArea = L"ChartAirFilter";
			series24->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series24->Color = System::Drawing::Color::DodgerBlue;
			series24->LabelBorderWidth = 2;
			series24->Legend = L"Legend1";
			series24->LegendText = L"Влажность ВМ, %RH";
			series24->Name = L"AirFilterSeries2";
			series24->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series25->BorderWidth = 3;
			series25->ChartArea = L"ChartAirFilter";
			series25->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series25->Color = System::Drawing::Color::Orange;
			series25->LabelBorderWidth = 2;
			series25->Legend = L"Legend1";
			series25->LegendText = L"Температура ВФ, °C";
			series25->Name = L"AirFilterSeries3";
			series25->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series26->BorderWidth = 3;
			series26->ChartArea = L"ChartAirFilter";
			series26->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series26->Color = System::Drawing::Color::MediumTurquoise;
			series26->LabelBorderWidth = 2;
			series26->Legend = L"Legend1";
			series26->LegendText = L"Влажность ВФ, %RH";
			series26->Name = L"AirFilterSeries4";
			series26->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			this->chartAirFilter->Series->Add(series23);
			this->chartAirFilter->Series->Add(series24);
			this->chartAirFilter->Series->Add(series25);
			this->chartAirFilter->Series->Add(series26);
			this->chartAirFilter->Size = System::Drawing::Size(265, 256);
			this->chartAirFilter->TabIndex = 31;
			this->chartAirFilter->Text = L"chart1";
			title7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			title7->Name = L"Title1";
			title7->Visible = false;
			this->chartAirFilter->Titles->Add(title7);
			this->chartAirFilter->Customize += gcnew System::EventHandler(this, &MainForm::chartAirFilter_Customize);
			// 
			// pnlAirFilterChartButtons
			// 
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterSelect4);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterSelect3);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterSelect2);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterSelect1);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterScrollRight);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterScrollLeft);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterScrollDown);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterScrollUp);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterSave);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterAutoScroll);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterZoomOut);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterZoomIn);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterAutoScale);
			this->pnlAirFilterChartButtons->Controls->Add(this->btnChartAirFilterClear);
			this->pnlAirFilterChartButtons->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlAirFilterChartButtons->Location = System::Drawing::Point(0, 297);
			this->pnlAirFilterChartButtons->Name = L"pnlAirFilterChartButtons";
			this->pnlAirFilterChartButtons->Size = System::Drawing::Size(265, 38);
			this->pnlAirFilterChartButtons->TabIndex = 30;
			// 
			// btnChartAirFilterSelect4
			// 
			this->btnChartAirFilterSelect4->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterSelect4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->btnChartAirFilterSelect4->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartAirFilterSelect4->ImageList = this->imageList16x16;
			this->btnChartAirFilterSelect4->Location = System::Drawing::Point(122, 3);
			this->btnChartAirFilterSelect4->Name = L"btnChartAirFilterSelect4";
			this->btnChartAirFilterSelect4->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterSelect4->TabIndex = 13;
			this->btnChartAirFilterSelect4->Text = L"4";
			this->btnChartAirFilterSelect4->UseVisualStyleBackColor = false;
			this->btnChartAirFilterSelect4->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterSelect4_Click);
			// 
			// btnChartAirFilterSelect3
			// 
			this->btnChartAirFilterSelect3->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterSelect3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->btnChartAirFilterSelect3->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartAirFilterSelect3->ImageList = this->imageList16x16;
			this->btnChartAirFilterSelect3->Location = System::Drawing::Point(116, 3);
			this->btnChartAirFilterSelect3->Name = L"btnChartAirFilterSelect3";
			this->btnChartAirFilterSelect3->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterSelect3->TabIndex = 12;
			this->btnChartAirFilterSelect3->Text = L"3";
			this->btnChartAirFilterSelect3->UseVisualStyleBackColor = false;
			this->btnChartAirFilterSelect3->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterSelect3_Click);
			// 
			// btnChartAirFilterSelect2
			// 
			this->btnChartAirFilterSelect2->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterSelect2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->btnChartAirFilterSelect2->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartAirFilterSelect2->ImageList = this->imageList16x16;
			this->btnChartAirFilterSelect2->Location = System::Drawing::Point(106, 3);
			this->btnChartAirFilterSelect2->Name = L"btnChartAirFilterSelect2";
			this->btnChartAirFilterSelect2->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterSelect2->TabIndex = 11;
			this->btnChartAirFilterSelect2->Text = L"2";
			this->btnChartAirFilterSelect2->UseVisualStyleBackColor = false;
			this->btnChartAirFilterSelect2->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterSelect2_Click);
			// 
			// btnChartAirFilterSelect1
			// 
			this->btnChartAirFilterSelect1->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterSelect1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(204)));
			this->btnChartAirFilterSelect1->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartAirFilterSelect1->ImageList = this->imageList16x16;
			this->btnChartAirFilterSelect1->Location = System::Drawing::Point(89, 3);
			this->btnChartAirFilterSelect1->Name = L"btnChartAirFilterSelect1";
			this->btnChartAirFilterSelect1->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterSelect1->TabIndex = 10;
			this->btnChartAirFilterSelect1->Text = L"1";
			this->btnChartAirFilterSelect1->UseVisualStyleBackColor = false;
			this->btnChartAirFilterSelect1->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterSelect1_Click);
			// 
			// btnChartAirFilterScrollRight
			// 
			this->btnChartAirFilterScrollRight->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterScrollRight->ImageIndex = 18;
			this->btnChartAirFilterScrollRight->ImageList = this->imageList16x16;
			this->btnChartAirFilterScrollRight->Location = System::Drawing::Point(179, 3);
			this->btnChartAirFilterScrollRight->Name = L"btnChartAirFilterScrollRight";
			this->btnChartAirFilterScrollRight->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterScrollRight->TabIndex = 9;
			this->btnChartAirFilterScrollRight->UseVisualStyleBackColor = false;
			this->btnChartAirFilterScrollRight->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterScrollRight_Click);
			// 
			// btnChartAirFilterScrollLeft
			// 
			this->btnChartAirFilterScrollLeft->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterScrollLeft->ImageIndex = 19;
			this->btnChartAirFilterScrollLeft->ImageList = this->imageList16x16;
			this->btnChartAirFilterScrollLeft->Location = System::Drawing::Point(167, 3);
			this->btnChartAirFilterScrollLeft->Name = L"btnChartAirFilterScrollLeft";
			this->btnChartAirFilterScrollLeft->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterScrollLeft->TabIndex = 8;
			this->btnChartAirFilterScrollLeft->UseVisualStyleBackColor = false;
			this->btnChartAirFilterScrollLeft->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterScrollLeft_Click);
			// 
			// btnChartAirFilterScrollDown
			// 
			this->btnChartAirFilterScrollDown->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterScrollDown->ImageIndex = 17;
			this->btnChartAirFilterScrollDown->ImageList = this->imageList16x16;
			this->btnChartAirFilterScrollDown->Location = System::Drawing::Point(151, 3);
			this->btnChartAirFilterScrollDown->Name = L"btnChartAirFilterScrollDown";
			this->btnChartAirFilterScrollDown->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterScrollDown->TabIndex = 7;
			this->btnChartAirFilterScrollDown->UseVisualStyleBackColor = false;
			this->btnChartAirFilterScrollDown->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterScrollDown_Click);
			// 
			// btnChartAirFilterScrollUp
			// 
			this->btnChartAirFilterScrollUp->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterScrollUp->ImageIndex = 16;
			this->btnChartAirFilterScrollUp->ImageList = this->imageList16x16;
			this->btnChartAirFilterScrollUp->Location = System::Drawing::Point(140, 3);
			this->btnChartAirFilterScrollUp->Name = L"btnChartAirFilterScrollUp";
			this->btnChartAirFilterScrollUp->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterScrollUp->TabIndex = 6;
			this->btnChartAirFilterScrollUp->UseVisualStyleBackColor = false;
			this->btnChartAirFilterScrollUp->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterScrollUp_Click);
			// 
			// btnChartAirFilterSave
			// 
			this->btnChartAirFilterSave->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterSave->ImageIndex = 15;
			this->btnChartAirFilterSave->ImageList = this->imageList16x16;
			this->btnChartAirFilterSave->Location = System::Drawing::Point(219, 3);
			this->btnChartAirFilterSave->Name = L"btnChartAirFilterSave";
			this->btnChartAirFilterSave->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterSave->TabIndex = 5;
			this->btnChartAirFilterSave->UseVisualStyleBackColor = false;
			this->btnChartAirFilterSave->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterSave_Click);
			// 
			// btnChartAirFilterAutoScroll
			// 
			this->btnChartAirFilterAutoScroll->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterAutoScroll->ImageIndex = 12;
			this->btnChartAirFilterAutoScroll->ImageList = this->imageList16x16;
			this->btnChartAirFilterAutoScroll->Location = System::Drawing::Point(64, 3);
			this->btnChartAirFilterAutoScroll->Name = L"btnChartAirFilterAutoScroll";
			this->btnChartAirFilterAutoScroll->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterAutoScroll->TabIndex = 4;
			this->btnChartAirFilterAutoScroll->UseVisualStyleBackColor = false;
			this->btnChartAirFilterAutoScroll->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterAutoScroll_Click);
			// 
			// btnChartAirFilterZoomOut
			// 
			this->btnChartAirFilterZoomOut->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterZoomOut->ImageIndex = 11;
			this->btnChartAirFilterZoomOut->ImageList = this->imageList16x16;
			this->btnChartAirFilterZoomOut->Location = System::Drawing::Point(42, 3);
			this->btnChartAirFilterZoomOut->Name = L"btnChartAirFilterZoomOut";
			this->btnChartAirFilterZoomOut->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterZoomOut->TabIndex = 3;
			this->btnChartAirFilterZoomOut->UseVisualStyleBackColor = false;
			this->btnChartAirFilterZoomOut->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterZoomOut_Click);
			// 
			// btnChartAirFilterZoomIn
			// 
			this->btnChartAirFilterZoomIn->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterZoomIn->ImageIndex = 10;
			this->btnChartAirFilterZoomIn->ImageList = this->imageList16x16;
			this->btnChartAirFilterZoomIn->Location = System::Drawing::Point(25, 3);
			this->btnChartAirFilterZoomIn->Name = L"btnChartAirFilterZoomIn";
			this->btnChartAirFilterZoomIn->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterZoomIn->TabIndex = 2;
			this->btnChartAirFilterZoomIn->UseVisualStyleBackColor = false;
			this->btnChartAirFilterZoomIn->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterZoomIn_Click);
			// 
			// btnChartAirFilterAutoScale
			// 
			this->btnChartAirFilterAutoScale->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterAutoScale->ImageIndex = 9;
			this->btnChartAirFilterAutoScale->ImageList = this->imageList16x16;
			this->btnChartAirFilterAutoScale->Location = System::Drawing::Point(3, 3);
			this->btnChartAirFilterAutoScale->Name = L"btnChartAirFilterAutoScale";
			this->btnChartAirFilterAutoScale->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterAutoScale->TabIndex = 1;
			this->btnChartAirFilterAutoScale->UseVisualStyleBackColor = false;
			this->btnChartAirFilterAutoScale->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterAutoScale_Click);
			// 
			// btnChartAirFilterClear
			// 
			this->btnChartAirFilterClear->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartAirFilterClear->ImageIndex = 7;
			this->btnChartAirFilterClear->ImageList = this->imageList16x16;
			this->btnChartAirFilterClear->Location = System::Drawing::Point(229, 3);
			this->btnChartAirFilterClear->Name = L"btnChartAirFilterClear";
			this->btnChartAirFilterClear->Size = System::Drawing::Size(33, 32);
			this->btnChartAirFilterClear->TabIndex = 0;
			this->btnChartAirFilterClear->UseVisualStyleBackColor = false;
			this->btnChartAirFilterClear->Click += gcnew System::EventHandler(this, &MainForm::btnChartAirFilterClear_Click);
			// 
			// splitter3
			// 
			this->splitter3->BackColor = System::Drawing::SystemColors::ControlLight;
			this->splitter3->Dock = System::Windows::Forms::DockStyle::Top;
			this->splitter3->Location = System::Drawing::Point(0, 294);
			this->splitter3->Name = L"splitter3";
			this->splitter3->Size = System::Drawing::Size(265, 3);
			this->splitter3->TabIndex = 28;
			this->splitter3->TabStop = false;
			// 
			// chartRootsPress
			// 
			this->chartRootsPress->BackColor = System::Drawing::Color::Transparent;
			chartArea8->AxisX->IntervalType = System::Windows::Forms::DataVisualization::Charting::DateTimeIntervalType::Seconds;
			chartArea8->AxisX->LabelStyle->Format = L"F0";
			chartArea8->AxisX->MajorGrid->Interval = 0;
			chartArea8->AxisX->MinorGrid->LineColor = System::Drawing::Color::Transparent;
			chartArea8->AxisX->ScaleView->SmallScrollMinSize = 0;
			chartArea8->AxisY->InterlacedColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(224)),
				static_cast<System::Int32>(static_cast<System::Byte>(224)), static_cast<System::Int32>(static_cast<System::Byte>(224)));
			chartArea8->AxisY->IntervalAutoMode = System::Windows::Forms::DataVisualization::Charting::IntervalAutoMode::VariableCount;
			chartArea8->AxisY->IsInterlaced = true;
			chartArea8->AxisY->IsStartedFromZero = false;
			chartArea8->AxisY->LabelAutoFitMaxFontSize = 12;
			chartArea8->AxisY->LabelStyle->Format = L"F0";
			chartArea8->AxisY->MinorGrid->Enabled = true;
			chartArea8->AxisY->MinorGrid->LineColor = System::Drawing::Color::Silver;
			chartArea8->AxisY->MinorTickMark->Enabled = true;
			chartArea8->AxisY->MinorTickMark->LineColor = System::Drawing::Color::Silver;
			chartArea8->AxisY->Title = L"Давление, кПа";
			chartArea8->AxisY->TitleFont = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
			chartArea8->AxisY2->IsStartedFromZero = false;
			chartArea8->CursorX->Interval = 0;
			chartArea8->CursorX->IsUserEnabled = true;
			chartArea8->CursorX->IsUserSelectionEnabled = true;
			chartArea8->CursorY->Interval = 0;
			chartArea8->CursorY->IsUserEnabled = true;
			chartArea8->CursorY->IsUserSelectionEnabled = true;
			chartArea8->Name = L"ChartRoots";
			this->chartRootsPress->ChartAreas->Add(chartArea8);
			this->chartRootsPress->Dock = System::Windows::Forms::DockStyle::Top;
			legend8->Docking = System::Windows::Forms::DataVisualization::Charting::Docking::Top;
			legend8->Name = L"Legend1";
			this->chartRootsPress->Legends->Add(legend8);
			this->chartRootsPress->Location = System::Drawing::Point(0, 38);
			this->chartRootsPress->MinimumSize = System::Drawing::Size(0, 256);
			this->chartRootsPress->Name = L"chartRootsPress";
			series27->BorderWidth = 3;
			series27->ChartArea = L"ChartRoots";
			series27->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series27->Color = System::Drawing::Color::RoyalBlue;
			series27->LabelBorderWidth = 2;
			series27->Legend = L"Legend1";
			series27->LegendText = L"КМ1";
			series27->Name = L"Press1";
			series27->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series28->BorderWidth = 3;
			series28->ChartArea = L"ChartRoots";
			series28->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series28->Color = System::Drawing::Color::LimeGreen;
			series28->LabelBorderWidth = 2;
			series28->Legend = L"Legend1";
			series28->LegendText = L"КМ2";
			series28->Name = L"Press2";
			series28->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series29->BorderWidth = 3;
			series29->ChartArea = L"ChartRoots";
			series29->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series29->Color = System::Drawing::Color::Tomato;
			series29->LabelBorderWidth = 2;
			series29->Legend = L"Legend1";
			series29->LegendText = L"КМ3";
			series29->Name = L"Press3";
			series29->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series30->BorderWidth = 3;
			series30->ChartArea = L"ChartRoots";
			series30->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series30->Color = System::Drawing::Color::Goldenrod;
			series30->LabelBorderWidth = 2;
			series30->Legend = L"Legend1";
			series30->LegendText = L"КМ4";
			series30->Name = L"Press4";
			series30->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series31->BorderWidth = 3;
			series31->ChartArea = L"ChartRoots";
			series31->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series31->Color = System::Drawing::Color::MediumTurquoise;
			series31->LabelBorderWidth = 2;
			series31->Legend = L"Legend1";
			series31->LegendText = L"КМ5";
			series31->Name = L"Press5";
			series31->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series32->BorderWidth = 3;
			series32->ChartArea = L"ChartRoots";
			series32->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series32->Color = System::Drawing::Color::DarkOrchid;
			series32->LabelBorderWidth = 2;
			series32->Legend = L"Legend1";
			series32->LegendText = L"КМ6";
			series32->Name = L"Press6";
			series32->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series33->BorderWidth = 2;
			series33->ChartArea = L"ChartRoots";
			series33->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series33->Color = System::Drawing::Color::CornflowerBlue;
			series33->LabelBorderWidth = 2;
			series33->Legend = L"Legend1";
			series33->LegendText = L"Расход КМ1, мс";
			series33->Name = L"FlowRateMs1";
			series33->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series34->BorderWidth = 2;
			series34->ChartArea = L"ChartRoots";
			series34->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series34->Color = System::Drawing::Color::LightGreen;
			series34->LabelBorderWidth = 2;
			series34->Legend = L"Legend1";
			series34->LegendText = L"Расход КМ2, мс";
			series34->Name = L"FlowRateMs2";
			series34->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series35->BorderWidth = 2;
			series35->ChartArea = L"ChartRoots";
			series35->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series35->Color = System::Drawing::Color::Salmon;
			series35->LabelBorderWidth = 2;
			series35->Legend = L"Legend1";
			series35->LegendText = L"Расход КМ3, мс";
			series35->Name = L"FlowRateMs3";
			series35->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series36->BorderWidth = 2;
			series36->ChartArea = L"ChartRoots";
			series36->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series36->Color = System::Drawing::Color::Wheat;
			series36->LabelBorderWidth = 2;
			series36->Legend = L"Legend1";
			series36->LegendText = L"Расход КМ4, мс";
			series36->Name = L"FlowRateMs4";
			series36->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series37->BorderWidth = 2;
			series37->ChartArea = L"ChartRoots";
			series37->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series37->Color = System::Drawing::Color::PaleTurquoise;
			series37->LabelBorderWidth = 2;
			series37->Legend = L"Legend1";
			series37->LegendText = L"Расход КМ5, мс";
			series37->Name = L"FlowRateMs5";
			series37->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			series38->BorderWidth = 2;
			series38->ChartArea = L"ChartRoots";
			series38->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::FastLine;
			series38->Color = System::Drawing::Color::Plum;
			series38->LabelBorderWidth = 2;
			series38->Legend = L"Legend1";
			series38->LegendText = L"Расход КМ6, мс";
			series38->Name = L"FlowRateMs6";
			series38->XValueType = System::Windows::Forms::DataVisualization::Charting::ChartValueType::DateTime;
			this->chartRootsPress->Series->Add(series27);
			this->chartRootsPress->Series->Add(series28);
			this->chartRootsPress->Series->Add(series29);
			this->chartRootsPress->Series->Add(series30);
			this->chartRootsPress->Series->Add(series31);
			this->chartRootsPress->Series->Add(series32);
			this->chartRootsPress->Series->Add(series33);
			this->chartRootsPress->Series->Add(series34);
			this->chartRootsPress->Series->Add(series35);
			this->chartRootsPress->Series->Add(series36);
			this->chartRootsPress->Series->Add(series37);
			this->chartRootsPress->Series->Add(series38);
			this->chartRootsPress->Size = System::Drawing::Size(265, 256);
			this->chartRootsPress->TabIndex = 27;
			title8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11));
			title8->Name = L"Title1";
			title8->Text = L"Датчики давления";
			this->chartRootsPress->Titles->Add(title8);
			this->chartRootsPress->Customize += gcnew System::EventHandler(this, &MainForm::chartRootsPress_Customize);
			// 
			// pnlRootsPressChart
			// 
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect6);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect5);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect4);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect3);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect2);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSelect1);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsScrollRight);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsScrollLeft);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsScrollDown);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsScrollUp);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsSave);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsAutoScroll);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsZoomOut);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsZoomIn);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsAutoScale);
			this->pnlRootsPressChart->Controls->Add(this->btnChartRootsClear);
			this->pnlRootsPressChart->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlRootsPressChart->Location = System::Drawing::Point(0, 0);
			this->pnlRootsPressChart->Name = L"pnlRootsPressChart";
			this->pnlRootsPressChart->Size = System::Drawing::Size(265, 38);
			this->pnlRootsPressChart->TabIndex = 26;
			// 
			// btnChartRootsSelect6
			// 
			this->btnChartRootsSelect6->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect6->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect6->ImageList = this->imageList16x16;
			this->btnChartRootsSelect6->Location = System::Drawing::Point(115, 3);
			this->btnChartRootsSelect6->Name = L"btnChartRootsSelect6";
			this->btnChartRootsSelect6->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect6->TabIndex = 15;
			this->btnChartRootsSelect6->Text = L"6";
			this->btnChartRootsSelect6->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect6->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect6_Click);
			// 
			// btnChartRootsSelect5
			// 
			this->btnChartRootsSelect5->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect5->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect5->ImageList = this->imageList16x16;
			this->btnChartRootsSelect5->Location = System::Drawing::Point(103, 3);
			this->btnChartRootsSelect5->Name = L"btnChartRootsSelect5";
			this->btnChartRootsSelect5->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect5->TabIndex = 14;
			this->btnChartRootsSelect5->Text = L"5";
			this->btnChartRootsSelect5->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect5->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect5_Click);
			// 
			// btnChartRootsSelect4
			// 
			this->btnChartRootsSelect4->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect4->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect4->ImageList = this->imageList16x16;
			this->btnChartRootsSelect4->Location = System::Drawing::Point(92, 3);
			this->btnChartRootsSelect4->Name = L"btnChartRootsSelect4";
			this->btnChartRootsSelect4->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect4->TabIndex = 13;
			this->btnChartRootsSelect4->Text = L"4";
			this->btnChartRootsSelect4->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect4->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect4_Click);
			// 
			// btnChartRootsSelect3
			// 
			this->btnChartRootsSelect3->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect3->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect3->ImageList = this->imageList16x16;
			this->btnChartRootsSelect3->Location = System::Drawing::Point(81, 3);
			this->btnChartRootsSelect3->Name = L"btnChartRootsSelect3";
			this->btnChartRootsSelect3->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect3->TabIndex = 12;
			this->btnChartRootsSelect3->Text = L"3";
			this->btnChartRootsSelect3->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect3->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect3_Click);
			// 
			// btnChartRootsSelect2
			// 
			this->btnChartRootsSelect2->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect2->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect2->ImageList = this->imageList16x16;
			this->btnChartRootsSelect2->Location = System::Drawing::Point(70, 3);
			this->btnChartRootsSelect2->Name = L"btnChartRootsSelect2";
			this->btnChartRootsSelect2->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect2->TabIndex = 11;
			this->btnChartRootsSelect2->Text = L"2";
			this->btnChartRootsSelect2->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect2->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect2_Click);
			// 
			// btnChartRootsSelect1
			// 
			this->btnChartRootsSelect1->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSelect1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->btnChartRootsSelect1->ForeColor = System::Drawing::SystemColors::WindowFrame;
			this->btnChartRootsSelect1->ImageList = this->imageList16x16;
			this->btnChartRootsSelect1->Location = System::Drawing::Point(58, 3);
			this->btnChartRootsSelect1->Name = L"btnChartRootsSelect1";
			this->btnChartRootsSelect1->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSelect1->TabIndex = 10;
			this->btnChartRootsSelect1->Text = L"1";
			this->btnChartRootsSelect1->UseVisualStyleBackColor = false;
			this->btnChartRootsSelect1->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSelect1_Click);
			// 
			// btnChartRootsScrollRight
			// 
			this->btnChartRootsScrollRight->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsScrollRight->ImageIndex = 18;
			this->btnChartRootsScrollRight->ImageList = this->imageList16x16;
			this->btnChartRootsScrollRight->Location = System::Drawing::Point(151, 3);
			this->btnChartRootsScrollRight->Name = L"btnChartRootsScrollRight";
			this->btnChartRootsScrollRight->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsScrollRight->TabIndex = 9;
			this->btnChartRootsScrollRight->UseVisualStyleBackColor = false;
			this->btnChartRootsScrollRight->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsScrollRight_Click);
			// 
			// btnChartRootsScrollLeft
			// 
			this->btnChartRootsScrollLeft->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsScrollLeft->ImageIndex = 19;
			this->btnChartRootsScrollLeft->ImageList = this->imageList16x16;
			this->btnChartRootsScrollLeft->Location = System::Drawing::Point(160, 3);
			this->btnChartRootsScrollLeft->Name = L"btnChartRootsScrollLeft";
			this->btnChartRootsScrollLeft->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsScrollLeft->TabIndex = 8;
			this->btnChartRootsScrollLeft->UseVisualStyleBackColor = false;
			this->btnChartRootsScrollLeft->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsScrollLeft_Click);
			// 
			// btnChartRootsScrollDown
			// 
			this->btnChartRootsScrollDown->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsScrollDown->ImageIndex = 17;
			this->btnChartRootsScrollDown->ImageList = this->imageList16x16;
			this->btnChartRootsScrollDown->Location = System::Drawing::Point(170, 3);
			this->btnChartRootsScrollDown->Name = L"btnChartRootsScrollDown";
			this->btnChartRootsScrollDown->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsScrollDown->TabIndex = 7;
			this->btnChartRootsScrollDown->UseVisualStyleBackColor = false;
			this->btnChartRootsScrollDown->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsScrollDown_Click);
			// 
			// btnChartRootsScrollUp
			// 
			this->btnChartRootsScrollUp->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsScrollUp->ImageIndex = 16;
			this->btnChartRootsScrollUp->ImageList = this->imageList16x16;
			this->btnChartRootsScrollUp->Location = System::Drawing::Point(180, 3);
			this->btnChartRootsScrollUp->Name = L"btnChartRootsScrollUp";
			this->btnChartRootsScrollUp->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsScrollUp->TabIndex = 6;
			this->btnChartRootsScrollUp->UseVisualStyleBackColor = false;
			this->btnChartRootsScrollUp->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsScrollUp_Click);
			// 
			// btnChartRootsSave
			// 
			this->btnChartRootsSave->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsSave->ImageIndex = 15;
			this->btnChartRootsSave->ImageList = this->imageList16x16;
			this->btnChartRootsSave->Location = System::Drawing::Point(209, 3);
			this->btnChartRootsSave->Name = L"btnChartRootsSave";
			this->btnChartRootsSave->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsSave->TabIndex = 5;
			this->btnChartRootsSave->UseVisualStyleBackColor = false;
			this->btnChartRootsSave->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsSave_Click);
			// 
			// btnChartRootsAutoScroll
			// 
			this->btnChartRootsAutoScroll->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsAutoScroll->ImageIndex = 12;
			this->btnChartRootsAutoScroll->ImageList = this->imageList16x16;
			this->btnChartRootsAutoScroll->Location = System::Drawing::Point(42, 3);
			this->btnChartRootsAutoScroll->Name = L"btnChartRootsAutoScroll";
			this->btnChartRootsAutoScroll->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsAutoScroll->TabIndex = 4;
			this->btnChartRootsAutoScroll->UseVisualStyleBackColor = false;
			this->btnChartRootsAutoScroll->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsAutoScroll_Click);
			// 
			// btnChartRootsZoomOut
			// 
			this->btnChartRootsZoomOut->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsZoomOut->ImageIndex = 11;
			this->btnChartRootsZoomOut->ImageList = this->imageList16x16;
			this->btnChartRootsZoomOut->Location = System::Drawing::Point(25, 3);
			this->btnChartRootsZoomOut->Name = L"btnChartRootsZoomOut";
			this->btnChartRootsZoomOut->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsZoomOut->TabIndex = 3;
			this->btnChartRootsZoomOut->UseVisualStyleBackColor = false;
			this->btnChartRootsZoomOut->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsZoomOut_Click);
			// 
			// btnChartRootsZoomIn
			// 
			this->btnChartRootsZoomIn->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsZoomIn->ImageIndex = 10;
			this->btnChartRootsZoomIn->ImageList = this->imageList16x16;
			this->btnChartRootsZoomIn->Location = System::Drawing::Point(16, 3);
			this->btnChartRootsZoomIn->Name = L"btnChartRootsZoomIn";
			this->btnChartRootsZoomIn->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsZoomIn->TabIndex = 2;
			this->btnChartRootsZoomIn->UseVisualStyleBackColor = false;
			this->btnChartRootsZoomIn->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsZoomIn_Click);
			// 
			// btnChartRootsAutoScale
			// 
			this->btnChartRootsAutoScale->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsAutoScale->ImageIndex = 9;
			this->btnChartRootsAutoScale->ImageList = this->imageList16x16;
			this->btnChartRootsAutoScale->Location = System::Drawing::Point(3, 3);
			this->btnChartRootsAutoScale->Name = L"btnChartRootsAutoScale";
			this->btnChartRootsAutoScale->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsAutoScale->TabIndex = 1;
			this->btnChartRootsAutoScale->UseVisualStyleBackColor = false;
			this->btnChartRootsAutoScale->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsAutoScale_Click);
			// 
			// btnChartRootsClear
			// 
			this->btnChartRootsClear->BackColor = System::Drawing::SystemColors::ButtonFace;
			this->btnChartRootsClear->ImageIndex = 7;
			this->btnChartRootsClear->ImageList = this->imageList16x16;
			this->btnChartRootsClear->Location = System::Drawing::Point(219, 3);
			this->btnChartRootsClear->Name = L"btnChartRootsClear";
			this->btnChartRootsClear->Size = System::Drawing::Size(33, 32);
			this->btnChartRootsClear->TabIndex = 0;
			this->btnChartRootsClear->UseVisualStyleBackColor = false;
			this->btnChartRootsClear->Click += gcnew System::EventHandler(this, &MainForm::btnChartRootsClear_Click);
			// 
			// lblRootsTitle
			// 
			this->lblRootsTitle->AutoSize = true;
			this->lblRootsTitle->Location = System::Drawing::Point(21, 15);
			this->lblRootsTitle->Name = L"lblRootsTitle";
			this->lblRootsTitle->Size = System::Drawing::Size(130, 13);
			this->lblRootsTitle->TabIndex = 29;
			this->lblRootsTitle->Text = L"Блок корневых модулей";
			// 
			// tbxRootPS6
			// 
			this->tbxRootPS6->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS6->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS6->Location = System::Drawing::Point(150, 458);
			this->tbxRootPS6->Name = L"tbxRootPS6";
			this->tbxRootPS6->ReadOnly = true;
			this->tbxRootPS6->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS6->TabIndex = 27;
			this->tbxRootPS6->Text = L"0";
			// 
			// tbxRootPS5
			// 
			this->tbxRootPS5->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS5->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS5->Location = System::Drawing::Point(439, 458);
			this->tbxRootPS5->Name = L"tbxRootPS5";
			this->tbxRootPS5->ReadOnly = true;
			this->tbxRootPS5->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS5->TabIndex = 26;
			this->tbxRootPS5->Text = L"0";
			// 
			// tbxRootPS4
			// 
			this->tbxRootPS4->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS4->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS4->Location = System::Drawing::Point(727, 458);
			this->tbxRootPS4->Name = L"tbxRootPS4";
			this->tbxRootPS4->ReadOnly = true;
			this->tbxRootPS4->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS4->TabIndex = 25;
			this->tbxRootPS4->Text = L"0";
			// 
			// tbxRootPS3
			// 
			this->tbxRootPS3->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS3->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS3->Location = System::Drawing::Point(727, 217);
			this->tbxRootPS3->Name = L"tbxRootPS3";
			this->tbxRootPS3->ReadOnly = true;
			this->tbxRootPS3->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS3->TabIndex = 24;
			this->tbxRootPS3->Text = L"0";
			// 
			// tbxRootPS2
			// 
			this->tbxRootPS2->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS2->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS2->Location = System::Drawing::Point(439, 217);
			this->tbxRootPS2->Name = L"tbxRootPS2";
			this->tbxRootPS2->ReadOnly = true;
			this->tbxRootPS2->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS2->TabIndex = 23;
			this->tbxRootPS2->Text = L"0";
			// 
			// tbxRootPS1
			// 
			this->tbxRootPS1->BackColor = System::Drawing::SystemColors::GradientActiveCaption;
			this->tbxRootPS1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->tbxRootPS1->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(64)), static_cast<System::Int32>(static_cast<System::Byte>(64)),
				static_cast<System::Int32>(static_cast<System::Byte>(64)));
			this->tbxRootPS1->Location = System::Drawing::Point(152, 217);
			this->tbxRootPS1->Name = L"tbxRootPS1";
			this->tbxRootPS1->ReadOnly = true;
			this->tbxRootPS1->Size = System::Drawing::Size(100, 23);
			this->tbxRootPS1->TabIndex = 22;
			this->tbxRootPS1->Text = L"0";
			// 
			// btnRootPump6
			// 
			this->btnRootPump6->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump6.Image")));
			this->btnRootPump6->Location = System::Drawing::Point(129, 382);
			this->btnRootPump6->Name = L"btnRootPump6";
			this->btnRootPump6->Size = System::Drawing::Size(52, 52);
			this->btnRootPump6->TabIndex = 21;
			this->btnRootPump6->UseVisualStyleBackColor = true;
			this->btnRootPump6->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump6_Click);
			// 
			// btnRootValve6
			// 
			this->btnRootValve6->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve6.Image")));
			this->btnRootValve6->Location = System::Drawing::Point(65, 429);
			this->btnRootValve6->Name = L"btnRootValve6";
			this->btnRootValve6->Size = System::Drawing::Size(52, 52);
			this->btnRootValve6->TabIndex = 20;
			this->btnRootValve6->UseVisualStyleBackColor = true;
			this->btnRootValve6->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve6_Click);
			// 
			// btnRootPump5
			// 
			this->btnRootPump5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump5.Image")));
			this->btnRootPump5->Location = System::Drawing::Point(416, 382);
			this->btnRootPump5->Name = L"btnRootPump5";
			this->btnRootPump5->Size = System::Drawing::Size(52, 52);
			this->btnRootPump5->TabIndex = 19;
			this->btnRootPump5->UseVisualStyleBackColor = true;
			this->btnRootPump5->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump5_Click);
			// 
			// btnRootPump4
			// 
			this->btnRootPump4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump4.Image")));
			this->btnRootPump4->Location = System::Drawing::Point(704, 382);
			this->btnRootPump4->Name = L"btnRootPump4";
			this->btnRootPump4->Size = System::Drawing::Size(52, 52);
			this->btnRootPump4->TabIndex = 18;
			this->btnRootPump4->UseVisualStyleBackColor = true;
			this->btnRootPump4->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump4_Click);
			// 
			// btnRootPump3
			// 
			this->btnRootPump3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump3.Image")));
			this->btnRootPump3->Location = System::Drawing::Point(704, 140);
			this->btnRootPump3->Name = L"btnRootPump3";
			this->btnRootPump3->Size = System::Drawing::Size(52, 52);
			this->btnRootPump3->TabIndex = 17;
			this->btnRootPump3->UseVisualStyleBackColor = true;
			this->btnRootPump3->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump3_Click);
			// 
			// btnRootPump2
			// 
			this->btnRootPump2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump2.Image")));
			this->btnRootPump2->Location = System::Drawing::Point(416, 140);
			this->btnRootPump2->Name = L"btnRootPump2";
			this->btnRootPump2->Size = System::Drawing::Size(52, 52);
			this->btnRootPump2->TabIndex = 16;
			this->btnRootPump2->UseVisualStyleBackColor = true;
			this->btnRootPump2->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump2_Click);
			// 
			// btnRootValve5
			// 
			this->btnRootValve5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve5.Image")));
			this->btnRootValve5->Location = System::Drawing::Point(352, 429);
			this->btnRootValve5->Name = L"btnRootValve5";
			this->btnRootValve5->Size = System::Drawing::Size(52, 52);
			this->btnRootValve5->TabIndex = 15;
			this->btnRootValve5->UseVisualStyleBackColor = true;
			this->btnRootValve5->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve5_Click);
			// 
			// btnRootValve4
			// 
			this->btnRootValve4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve4.Image")));
			this->btnRootValve4->Location = System::Drawing::Point(640, 429);
			this->btnRootValve4->Name = L"btnRootValve4";
			this->btnRootValve4->Size = System::Drawing::Size(52, 52);
			this->btnRootValve4->TabIndex = 14;
			this->btnRootValve4->UseVisualStyleBackColor = true;
			this->btnRootValve4->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve4_Click);
			// 
			// btnRootValve3
			// 
			this->btnRootValve3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve3.Image")));
			this->btnRootValve3->Location = System::Drawing::Point(640, 188);
			this->btnRootValve3->Name = L"btnRootValve3";
			this->btnRootValve3->Size = System::Drawing::Size(52, 52);
			this->btnRootValve3->TabIndex = 13;
			this->btnRootValve3->UseVisualStyleBackColor = true;
			this->btnRootValve3->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve3_Click);
			// 
			// btnRootValve2
			// 
			this->btnRootValve2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve2.Image")));
			this->btnRootValve2->Location = System::Drawing::Point(352, 188);
			this->btnRootValve2->Name = L"btnRootValve2";
			this->btnRootValve2->Size = System::Drawing::Size(52, 52);
			this->btnRootValve2->TabIndex = 12;
			this->btnRootValve2->UseVisualStyleBackColor = true;
			this->btnRootValve2->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve2_Click);
			// 
			// btnRootPump1
			// 
			this->btnRootPump1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootPump1.Image")));
			this->btnRootPump1->Location = System::Drawing::Point(129, 140);
			this->btnRootPump1->Name = L"btnRootPump1";
			this->btnRootPump1->Size = System::Drawing::Size(52, 52);
			this->btnRootPump1->TabIndex = 11;
			this->btnRootPump1->UseVisualStyleBackColor = true;
			this->btnRootPump1->Click += gcnew System::EventHandler(this, &MainForm::btnRootPump1_Click);
			// 
			// btnRootValve1
			// 
			this->btnRootValve1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRootValve1.Image")));
			this->btnRootValve1->Location = System::Drawing::Point(65, 188);
			this->btnRootValve1->Name = L"btnRootValve1";
			this->btnRootValve1->Size = System::Drawing::Size(52, 52);
			this->btnRootValve1->TabIndex = 5;
			this->btnRootValve1->UseVisualStyleBackColor = true;
			this->btnRootValve1->Click += gcnew System::EventHandler(this, &MainForm::btnRootValve1_Click);
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(0, 0);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(908, 506);
			this->pictureBox1->TabIndex = 28;
			this->pictureBox1->TabStop = false;
			// 
			// pageConveyer
			// 
			this->pageConveyer->Controls->Add(this->pnlConveyer);
			this->pageConveyer->ImageIndex = 12;
			this->pageConveyer->Location = System::Drawing::Point(4, 42);
			this->pageConveyer->Name = L"pageConveyer";
			this->pageConveyer->Size = System::Drawing::Size(1176, 633);
			this->pageConveyer->TabIndex = 6;
			this->pageConveyer->Text = L"Конвейер";
			this->pageConveyer->UseVisualStyleBackColor = true;
			// 
			// pnlConveyer
			// 
			this->pnlConveyer->Controls->Add(this->chbRoot6Enable);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot6Status);
			this->pnlConveyer->Controls->Add(this->chbRoot5Enable);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot5Status);
			this->pnlConveyer->Controls->Add(this->chbRoot4Enable);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot4Status);
			this->pnlConveyer->Controls->Add(this->chbRoot3Enable);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot3Status);
			this->pnlConveyer->Controls->Add(this->chbRoot2Enable);
			this->pnlConveyer->Controls->Add(this->chbRoot1Enable);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot2Status);
			this->pnlConveyer->Controls->Add(this->lblConveyerPhotoperiodSpec);
			this->pnlConveyer->Controls->Add(this->lblConveyerPhotoperiod);
			this->pnlConveyer->Controls->Add(this->cmbConveyerPhotoperiod);
			this->pnlConveyer->Controls->Add(this->lblConveyerLightStatus);
			this->pnlConveyer->Controls->Add(this->lblConveyerLight);
			this->pnlConveyer->Controls->Add(this->lblConveyerRoot1Status);
			this->pnlConveyer->Controls->Add(this->lblConveyerBuaStatus);
			this->pnlConveyer->Controls->Add(this->lblConveyerBua);
			this->pnlConveyer->Controls->Add(this->lblConveyerStatus);
			this->pnlConveyer->Controls->Add(this->btnStartConveyer);
			this->pnlConveyer->Controls->Add(this->lblConveyerTitle);
			this->pnlConveyer->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlConveyer->Location = System::Drawing::Point(0, 0);
			this->pnlConveyer->Name = L"pnlConveyer";
			this->pnlConveyer->Size = System::Drawing::Size(1176, 633);
			this->pnlConveyer->TabIndex = 0;
			// 
			// chbRoot6Enable
			// 
			this->chbRoot6Enable->AutoSize = true;
			this->chbRoot6Enable->Location = System::Drawing::Point(480, 444);
			this->chbRoot6Enable->Name = L"chbRoot6Enable";
			this->chbRoot6Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot6Enable->TabIndex = 53;
			this->chbRoot6Enable->Text = L"КМ6";
			this->chbRoot6Enable->UseVisualStyleBackColor = true;
			this->chbRoot6Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot6Enable_CheckedChanged);
			// 
			// lblConveyerRoot6Status
			// 
			this->lblConveyerRoot6Status->AutoSize = true;
			this->lblConveyerRoot6Status->Location = System::Drawing::Point(602, 445);
			this->lblConveyerRoot6Status->Name = L"lblConveyerRoot6Status";
			this->lblConveyerRoot6Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot6Status->TabIndex = 52;
			this->lblConveyerRoot6Status->Text = L"Остановлен";
			// 
			// chbRoot5Enable
			// 
			this->chbRoot5Enable->AutoSize = true;
			this->chbRoot5Enable->Location = System::Drawing::Point(480, 398);
			this->chbRoot5Enable->Name = L"chbRoot5Enable";
			this->chbRoot5Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot5Enable->TabIndex = 51;
			this->chbRoot5Enable->Text = L"КМ5";
			this->chbRoot5Enable->UseVisualStyleBackColor = true;
			this->chbRoot5Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot5Enable_CheckedChanged);
			// 
			// lblConveyerRoot5Status
			// 
			this->lblConveyerRoot5Status->AutoSize = true;
			this->lblConveyerRoot5Status->Location = System::Drawing::Point(602, 399);
			this->lblConveyerRoot5Status->Name = L"lblConveyerRoot5Status";
			this->lblConveyerRoot5Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot5Status->TabIndex = 50;
			this->lblConveyerRoot5Status->Text = L"Остановлен";
			// 
			// chbRoot4Enable
			// 
			this->chbRoot4Enable->AutoSize = true;
			this->chbRoot4Enable->Location = System::Drawing::Point(480, 352);
			this->chbRoot4Enable->Name = L"chbRoot4Enable";
			this->chbRoot4Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot4Enable->TabIndex = 49;
			this->chbRoot4Enable->Text = L"КМ4";
			this->chbRoot4Enable->UseVisualStyleBackColor = true;
			this->chbRoot4Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot4Enable_CheckedChanged);
			// 
			// lblConveyerRoot4Status
			// 
			this->lblConveyerRoot4Status->AutoSize = true;
			this->lblConveyerRoot4Status->Location = System::Drawing::Point(602, 354);
			this->lblConveyerRoot4Status->Name = L"lblConveyerRoot4Status";
			this->lblConveyerRoot4Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot4Status->TabIndex = 48;
			this->lblConveyerRoot4Status->Text = L"Остановлен";
			// 
			// chbRoot3Enable
			// 
			this->chbRoot3Enable->AutoSize = true;
			this->chbRoot3Enable->Location = System::Drawing::Point(480, 306);
			this->chbRoot3Enable->Name = L"chbRoot3Enable";
			this->chbRoot3Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot3Enable->TabIndex = 47;
			this->chbRoot3Enable->Text = L"КМ3";
			this->chbRoot3Enable->UseVisualStyleBackColor = true;
			this->chbRoot3Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot3Enable_CheckedChanged);
			// 
			// lblConveyerRoot3Status
			// 
			this->lblConveyerRoot3Status->AutoSize = true;
			this->lblConveyerRoot3Status->Location = System::Drawing::Point(602, 308);
			this->lblConveyerRoot3Status->Name = L"lblConveyerRoot3Status";
			this->lblConveyerRoot3Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot3Status->TabIndex = 46;
			this->lblConveyerRoot3Status->Text = L"Остановлен";
			// 
			// chbRoot2Enable
			// 
			this->chbRoot2Enable->AutoSize = true;
			this->chbRoot2Enable->Location = System::Drawing::Point(480, 260);
			this->chbRoot2Enable->Name = L"chbRoot2Enable";
			this->chbRoot2Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot2Enable->TabIndex = 45;
			this->chbRoot2Enable->Text = L"КМ2";
			this->chbRoot2Enable->UseVisualStyleBackColor = true;
			this->chbRoot2Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot2Enable_CheckedChanged);
			// 
			// chbRoot1Enable
			// 
			this->chbRoot1Enable->AutoSize = true;
			this->chbRoot1Enable->Location = System::Drawing::Point(480, 214);
			this->chbRoot1Enable->Name = L"chbRoot1Enable";
			this->chbRoot1Enable->Size = System::Drawing::Size(48, 17);
			this->chbRoot1Enable->TabIndex = 44;
			this->chbRoot1Enable->Text = L"КМ1";
			this->chbRoot1Enable->UseVisualStyleBackColor = true;
			this->chbRoot1Enable->CheckedChanged += gcnew System::EventHandler(this, &MainForm::chbRoot1Enable_CheckedChanged);
			// 
			// lblConveyerRoot2Status
			// 
			this->lblConveyerRoot2Status->AutoSize = true;
			this->lblConveyerRoot2Status->Location = System::Drawing::Point(602, 261);
			this->lblConveyerRoot2Status->Name = L"lblConveyerRoot2Status";
			this->lblConveyerRoot2Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot2Status->TabIndex = 43;
			this->lblConveyerRoot2Status->Text = L"Остановлен";
			// 
			// lblConveyerPhotoperiodSpec
			// 
			this->lblConveyerPhotoperiodSpec->AutoSize = true;
			this->lblConveyerPhotoperiodSpec->Location = System::Drawing::Point(316, 73);
			this->lblConveyerPhotoperiodSpec->Name = L"lblConveyerPhotoperiodSpec";
			this->lblConveyerPhotoperiodSpec->Size = System::Drawing::Size(165, 13);
			this->lblConveyerPhotoperiodSpec->TabIndex = 41;
			this->lblConveyerPhotoperiodSpec->Text = L"(720 мин - 12 ч; 1440 мин - 24 ч)";
			// 
			// lblConveyerPhotoperiod
			// 
			this->lblConveyerPhotoperiod->AutoSize = true;
			this->lblConveyerPhotoperiod->Location = System::Drawing::Point(21, 73);
			this->lblConveyerPhotoperiod->Name = L"lblConveyerPhotoperiod";
			this->lblConveyerPhotoperiod->Size = System::Drawing::Size(97, 13);
			this->lblConveyerPhotoperiod->TabIndex = 40;
			this->lblConveyerPhotoperiod->Text = L"Фотопериод, мин";
			// 
			// cmbConveyerPhotoperiod
			// 
			this->cmbConveyerPhotoperiod->FormattingEnabled = true;
			this->cmbConveyerPhotoperiod->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"720", L"1440", L"43200" });
			this->cmbConveyerPhotoperiod->Location = System::Drawing::Point(189, 73);
			this->cmbConveyerPhotoperiod->Name = L"cmbConveyerPhotoperiod";
			this->cmbConveyerPhotoperiod->Size = System::Drawing::Size(121, 21);
			this->cmbConveyerPhotoperiod->TabIndex = 39;
			this->cmbConveyerPhotoperiod->Text = L"43200";
			this->cmbConveyerPhotoperiod->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::cmbConveyerPhotoperiod_SelectedIndexChanged);
			this->cmbConveyerPhotoperiod->TextUpdate += gcnew System::EventHandler(this, &MainForm::cmbConveyerPhotoperiod_TextUpdate);
			// 
			// lblConveyerLightStatus
			// 
			this->lblConveyerLightStatus->AutoSize = true;
			this->lblConveyerLightStatus->Location = System::Drawing::Point(124, 261);
			this->lblConveyerLightStatus->Name = L"lblConveyerLightStatus";
			this->lblConveyerLightStatus->Size = System::Drawing::Size(68, 13);
			this->lblConveyerLightStatus->TabIndex = 38;
			this->lblConveyerLightStatus->Text = L"Остановлен";
			// 
			// lblConveyerLight
			// 
			this->lblConveyerLight->AutoSize = true;
			this->lblConveyerLight->Location = System::Drawing::Point(21, 261);
			this->lblConveyerLight->Name = L"lblConveyerLight";
			this->lblConveyerLight->Size = System::Drawing::Size(29, 13);
			this->lblConveyerLight->TabIndex = 37;
			this->lblConveyerLight->Text = L"ОСВ";
			// 
			// lblConveyerRoot1Status
			// 
			this->lblConveyerRoot1Status->AutoSize = true;
			this->lblConveyerRoot1Status->Location = System::Drawing::Point(602, 215);
			this->lblConveyerRoot1Status->Name = L"lblConveyerRoot1Status";
			this->lblConveyerRoot1Status->Size = System::Drawing::Size(68, 13);
			this->lblConveyerRoot1Status->TabIndex = 36;
			this->lblConveyerRoot1Status->Text = L"Остановлен";
			// 
			// lblConveyerBuaStatus
			// 
			this->lblConveyerBuaStatus->AutoSize = true;
			this->lblConveyerBuaStatus->Location = System::Drawing::Point(124, 215);
			this->lblConveyerBuaStatus->Name = L"lblConveyerBuaStatus";
			this->lblConveyerBuaStatus->Size = System::Drawing::Size(68, 13);
			this->lblConveyerBuaStatus->TabIndex = 35;
			this->lblConveyerBuaStatus->Text = L"Остановлен";
			// 
			// lblConveyerBua
			// 
			this->lblConveyerBua->AutoSize = true;
			this->lblConveyerBua->Location = System::Drawing::Point(21, 215);
			this->lblConveyerBua->Name = L"lblConveyerBua";
			this->lblConveyerBua->Size = System::Drawing::Size(29, 13);
			this->lblConveyerBua->TabIndex = 33;
			this->lblConveyerBua->Text = L"БУА";
			// 
			// lblConveyerStatus
			// 
			this->lblConveyerStatus->AutoSize = true;
			this->lblConveyerStatus->Location = System::Drawing::Point(186, 129);
			this->lblConveyerStatus->Name = L"lblConveyerStatus";
			this->lblConveyerStatus->Size = System::Drawing::Size(68, 13);
			this->lblConveyerStatus->TabIndex = 32;
			this->lblConveyerStatus->Text = L"Остановлен";
			// 
			// btnStartConveyer
			// 
			this->btnStartConveyer->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->btnStartConveyer->ImageIndex = 12;
			this->btnStartConveyer->ImageList = this->imageList32x32;
			this->btnStartConveyer->Location = System::Drawing::Point(24, 127);
			this->btnStartConveyer->Name = L"btnStartConveyer";
			this->btnStartConveyer->Size = System::Drawing::Size(100, 41);
			this->btnStartConveyer->TabIndex = 31;
			this->btnStartConveyer->Text = L"Включить";
			this->btnStartConveyer->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			this->btnStartConveyer->UseVisualStyleBackColor = true;
			this->btnStartConveyer->Click += gcnew System::EventHandler(this, &MainForm::btnStartConveyer_Click);
			// 
			// lblConveyerTitle
			// 
			this->lblConveyerTitle->AutoSize = true;
			this->lblConveyerTitle->Location = System::Drawing::Point(21, 15);
			this->lblConveyerTitle->Name = L"lblConveyerTitle";
			this->lblConveyerTitle->Size = System::Drawing::Size(272, 13);
			this->lblConveyerTitle->TabIndex = 30;
			this->lblConveyerTitle->Text = L"Конвейер - автоматическое выращивание растений";
			// 
			// pageLog
			// 
			this->pageLog->Controls->Add(this->rtbLog);
			this->pageLog->ImageIndex = 3;
			this->pageLog->Location = System::Drawing::Point(4, 42);
			this->pageLog->Name = L"pageLog";
			this->pageLog->Padding = System::Windows::Forms::Padding(3);
			this->pageLog->Size = System::Drawing::Size(1176, 633);
			this->pageLog->TabIndex = 2;
			this->pageLog->Text = L"Журнал";
			this->pageLog->UseVisualStyleBackColor = true;
			// 
			// pageParams
			// 
			this->pageParams->Controls->Add(this->pnlRootsDebugOut);
			this->pageParams->Controls->Add(this->gpbSubsystems);
			this->pageParams->Controls->Add(this->gpbUartParams);
			this->pageParams->ImageIndex = 2;
			this->pageParams->Location = System::Drawing::Point(4, 42);
			this->pageParams->Name = L"pageParams";
			this->pageParams->Padding = System::Windows::Forms::Padding(3);
			this->pageParams->Size = System::Drawing::Size(1176, 633);
			this->pageParams->TabIndex = 3;
			this->pageParams->Text = L"Параметры";
			this->pageParams->UseVisualStyleBackColor = true;
			// 
			// pnlRootsDebugOut
			// 
			this->pnlRootsDebugOut->Controls->Add(this->rtbDebugOut);
			this->pnlRootsDebugOut->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlRootsDebugOut->Location = System::Drawing::Point(3, 230);
			this->pnlRootsDebugOut->Name = L"pnlRootsDebugOut";
			this->pnlRootsDebugOut->Size = System::Drawing::Size(1170, 241);
			this->pnlRootsDebugOut->TabIndex = 30;
			// 
			// rtbDebugOut
			// 
			this->rtbDebugOut->BackColor = System::Drawing::SystemColors::Info;
			this->rtbDebugOut->Dock = System::Windows::Forms::DockStyle::Fill;
			this->rtbDebugOut->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->rtbDebugOut->Location = System::Drawing::Point(0, 0);
			this->rtbDebugOut->Name = L"rtbDebugOut";
			this->rtbDebugOut->ReadOnly = true;
			this->rtbDebugOut->Size = System::Drawing::Size(1170, 241);
			this->rtbDebugOut->TabIndex = 0;
			this->rtbDebugOut->Text = L"";
			// 
			// gpbSubsystems
			// 
			this->gpbSubsystems->Controls->Add(this->clbSubsystems);
			this->gpbSubsystems->Dock = System::Windows::Forms::DockStyle::Top;
			this->gpbSubsystems->Location = System::Drawing::Point(3, 101);
			this->gpbSubsystems->Name = L"gpbSubsystems";
			this->gpbSubsystems->Size = System::Drawing::Size(1170, 129);
			this->gpbSubsystems->TabIndex = 4;
			this->gpbSubsystems->TabStop = false;
			this->gpbSubsystems->Text = L"Подсистемы";
			// 
			// clbSubsystems
			// 
			this->clbSubsystems->CheckOnClick = true;
			this->clbSubsystems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->clbSubsystems->FormattingEnabled = true;
			this->clbSubsystems->Items->AddRange(gcnew cli::array< System::Object^  >(6) {
				L"БУА - Блок Увлажнения и Аэрации", L"БКМ - Блок Корневых Модулей",
					L"ПОСВ - Платы Освещения и Вентиляции", L"ВФ - Воздушный фильтр", L"ВМ - Вегетационный модуль", L"Отладочные регистры"
			});
			this->clbSubsystems->Location = System::Drawing::Point(3, 16);
			this->clbSubsystems->Name = L"clbSubsystems";
			this->clbSubsystems->Size = System::Drawing::Size(1164, 110);
			this->clbSubsystems->TabIndex = 0;
			this->clbSubsystems->ItemCheck += gcnew System::Windows::Forms::ItemCheckEventHandler(this, &MainForm::clbSubsystems_ItemCheck);
			// 
			// timDateTime
			// 
			this->timDateTime->Interval = 1000;
			this->timDateTime->Tick += gcnew System::EventHandler(this, &MainForm::timDateTime_Tick);
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1184, 731);
			this->Controls->Add(this->tcMain);
			this->Controls->Add(this->pnlActions);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MinimumSize = System::Drawing::Size(1200, 770);
			this->Name = L"MainForm";
			this->Text = L"Витацикл-Т";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);
			this->FormClosed += gcnew System::Windows::Forms::FormClosedEventHandler(this, &MainForm::MainForm_FormClosed);
			this->Resize += gcnew System::EventHandler(this, &MainForm::MainForm_Resize);
			this->gpbUartParams->ResumeLayout(false);
			this->gpbUartParams->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudChartHistory))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudPollPeriod))->EndInit();
			this->pnlActions->ResumeLayout(false);
			this->pnlActions->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->EndInit();
			this->panel2->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartPressure))->EndInit();
			this->pnlChartPressure1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartConduct))->EndInit();
			this->pnlChartConduct->ResumeLayout(false);
			this->tcMain->ResumeLayout(false);
			this->pageMain->ResumeLayout(false);
			this->pnlMain->ResumeLayout(false);
			this->pnlMain->PerformLayout();
			this->pnlShortInfo->ResumeLayout(false);
			this->pnlShortInfo->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxSettingsBoard))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxConveyerBoard))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxRootsBoard))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxLightBoard))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxBuaBoard))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxVtcBanner))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbxMain))->EndInit();
			this->pageLight->ResumeLayout(false);
			this->gpbLightPanels->ResumeLayout(false);
			this->gpbLightPanels->PerformLayout();
			this->gpbTempMonitor->ResumeLayout(false);
			this->gpbTempMonitor->PerformLayout();
			this->gpbFanControl->ResumeLayout(false);
			this->gpbFanControl->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbFanBlow))->EndInit();
			this->gpbLightControl->ResumeLayout(false);
			this->gpbLightControl->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbRedLight))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trbWhiteLight))->EndInit();
			this->pageBua->ResumeLayout(false);
			this->panel4->ResumeLayout(false);
			this->gpbMakeWaterParams->ResumeLayout(false);
			this->gpbMakeWaterParams->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDelayImpl))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudLoThreshold))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudHiThreshold))->EndInit();
			this->gpbBuaParams->ResumeLayout(false);
			this->gpbBuaParams->PerformLayout();
			this->panel3->ResumeLayout(false);
			this->panel3->PerformLayout();
			this->pageRoots->ResumeLayout(false);
			this->pageRoots->PerformLayout();
			this->pnlAirFilter->ResumeLayout(false);
			this->pnlAirFilter->PerformLayout();
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartAirFilter))->EndInit();
			this->pnlAirFilterChartButtons->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartRootsPress))->EndInit();
			this->pnlRootsPressChart->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->pageConveyer->ResumeLayout(false);
			this->pnlConveyer->ResumeLayout(false);
			this->pnlConveyer->PerformLayout();
			this->pageLog->ResumeLayout(false);
			this->pageParams->ResumeLayout(false);
			this->pnlRootsDebugOut->ResumeLayout(false);
			this->gpbSubsystems->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion

	private: delegate void LogHandler(String^ message);
	private: delegate void NativeLogDelegate(const char* message, void* context);
	private: delegate void SetChartOptions();
	private: delegate void ResetChartOptions();

	private:
		ModbusManager^ modbusMgr_;
		Conveyer^ conveyer_;

		BuaData* bua_;
		LightData* light_;
		RootsData* roots_;
		AirFilterData* airFilter_;
		MkVmData* mkVm_;

		LogHandler^ logHandlerDelegate_;
		GCHandle logHandlerHandle_;

		NativeLogDelegate^ nativeLogCallbackDelegate_;
		GCHandle nativeLogCallbackHandle_;

		Object^ syncLock_;

		PrivateFontCollection^ fontCollectionBold_;
		PrivateFontCollection^ fontCollectionRegular_;
		PrivateFontCollection^ fontCollectionNarrow_;
		List<String^>^ tempFontFiles_;

		MyChart* chartCond_;
		MyChart* chartPress_;
		MyChart* chartRoots_;
		MyChart* chartAirFilter_;

		PiecewiseLinearCalibrator* plCalibr_;

		String^ copyright_;

		Series^ rootsSeriesPress1;
		Series^ rootsSeriesPress2;
		Series^ rootsSeriesPress3;
		Series^ rootsSeriesPress4;
		Series^ rootsSeriesPress5;
		Series^ rootsSeriesPress6;
		Series^ rootsSeriesFlowRate1; // INFO: Flow rate Roots1, ms
		Series^ rootsSeriesFlowRate2; // INFO: Flow rate Roots2, ms
		Series^ rootsSeriesFlowRate3; // INFO: Flow rate Roots2, ms
		Series^ rootsSeriesFlowRate4; // INFO: Flow rate Roots2, ms
		Series^ rootsSeriesFlowRate5; // INFO: Flow rate Roots2, ms
		Series^ rootsSeriesFlowRate6; // INFO: Flow rate Roots2, ms
		Series^ buaSeriesConduct;
		Series^ buaSeriesPress1;
		Series^ buaSeriesPress2;
		Series^ airFilterSeries1; // Air filter temperature
		Series^ airFilterSeries2; // Air filter humidity
		Series^ airFilterSeries3; // Roots temperature
		Series^ airFilterSeries4; // Roots humidity

		static System::Decimal chartHistoryValue_;

	public:
		MainForm(void)
		{
			InitializeComponent();

			// Vitacycle initialize...
			SetupLogger();

			VtcDataInitialize();
			VersionInitialize();

			FontInitialize();

			BuaInitialize();
			RootsInitialize();
			LightInitialize();
			ModbusInitialize();
			ConveyerInitialize();
			TimerInitialize();

			AdjustComponents();
			UpdateDateTime();
			SetTooltips();

			if (this->InvokeRequired)
				this->Invoke(gcnew Action(this, &MainForm::GetAvailablePorts));

			InitializeChart();

			ShowGreeting();
			ShowLoadResources();
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}

			Logger::SetLogger(nullptr, nullptr);

			if (logHandlerHandle_.IsAllocated)
				logHandlerHandle_.Free();

			if (nativeLogCallbackHandle_.IsAllocated)
				nativeLogCallbackHandle_.Free();

			delete modbusMgr_;
			delete conveyer_;
			delete bua_;
			delete light_;
			delete roots_;
			delete airFilter_;
			delete mkVm_;
			delete chartCond_;
			delete chartPress_;
			delete chartRoots_;
			delete chartAirFilter_;
			delete syncLock_;
			delete plCalibr_;
			delete rootsSeriesPress1;
			delete rootsSeriesPress2;
			delete rootsSeriesPress3;
			delete rootsSeriesPress4;
			delete rootsSeriesPress5;
			delete rootsSeriesPress6;
			delete rootsSeriesFlowRate1;
			delete rootsSeriesFlowRate2;
			delete rootsSeriesFlowRate3;
			delete rootsSeriesFlowRate4;
			delete rootsSeriesFlowRate5;
			delete rootsSeriesFlowRate6;
			delete buaSeriesConduct;
			delete buaSeriesPress1;
			delete buaSeriesPress2;
			delete airFilterSeries1;
			delete airFilterSeries2;
			delete airFilterSeries3;
			delete airFilterSeries4;

			modbusMgr_ = nullptr;
			conveyer_ = nullptr;
			bua_ = nullptr;
			light_ = nullptr;
			roots_ = nullptr;
			airFilter_ = nullptr;
			mkVm_ = nullptr;
			chartCond_ = nullptr;
			chartPress_ = nullptr;
			chartRoots_ = nullptr;
			chartAirFilter_ = nullptr;
			syncLock_ = nullptr;
			plCalibr_ = nullptr;
			rootsSeriesPress1 = nullptr;
			rootsSeriesPress2 = nullptr;
			rootsSeriesPress3 = nullptr;
			rootsSeriesPress4 = nullptr;
			rootsSeriesPress5 = nullptr;
			rootsSeriesPress6 = nullptr;
			rootsSeriesFlowRate1 = nullptr;
			rootsSeriesFlowRate2 = nullptr;
			rootsSeriesFlowRate3 = nullptr;
			rootsSeriesFlowRate4 = nullptr;
			rootsSeriesFlowRate5 = nullptr;
			rootsSeriesFlowRate6 = nullptr;
			buaSeriesConduct = nullptr;
			buaSeriesPress1 = nullptr;
			buaSeriesPress2 = nullptr;
			airFilterSeries1 = nullptr;
			airFilterSeries2 = nullptr;
			airFilterSeries3 = nullptr;
			airFilterSeries4 = nullptr;
		}

	private: void ShowGreeting()
	{
		rtbLog->Text = "Welcome to Vitacycle control program!\n*************************************\n\n";
	}

	private: void VtcDataInitialize()
	{
		bua_ = new BuaData();
		light_ = new LightData();
		roots_ = new RootsData();
		airFilter_ = new AirFilterData();
		mkVm_ = new MkVmData();

		copyright_ = "Vitacycle © 2026 Nikolai Gurin (negurin) theshitcode@mail.ru";
	}

	private: void VersionInitialize()
	{
		DateTime date = DateTime::Parse(gcnew String(__DATE__), CultureInfo::InvariantCulture);
		TimeSpan time = TimeSpan::Parse(gcnew String(__TIME__), CultureInfo::InvariantCulture);

		String^ stamp = String::Format("{0:yyyyMMdd}-{1:hhmmss}", date, time);

		String^ design = " [ # 2026 ]";

		lblVersion->Text = "Версия: " + stamp + design;
	}

	private: void GetAvailablePorts()
	{
		try
		{
			cli::array<String^>^ ports = SerialPort::GetPortNames();

			if (ports->Length != this->cmbPorts->Items->Count)
			{
				this->cmbPorts->Items->Clear();

				for each (String ^ port in ports)
				{
					this->cmbPorts->Items->Add(port);
				}

				if (this->cmbPorts->Items->Count > 0)
					this->cmbPorts->SelectedIndex = 0;
			}
			else if (this->cmbPorts->Items->Count > 0)
			{
				if (this->btnOpenPort->Enabled == false)
					this->btnOpenPort->Enabled = true;
			}
			else
			{
				if (this->btnOpenPort->Enabled)
				{
					ShowInfo("No COM ports found!\n");
					this->btnOpenPort->Enabled = false;
				}
			}
		}
		catch (Exception^ ex)
		{
			ShowInfo("Error reading COM ports: " + ex->Message);
		}
	}

	private: void AdjustComponents()
	{
		for (int i = 0; i < light_->LightMaxAddress; i++)
		{
			this->chlbLightPlates->Items->Add("Панель " + (i + 1));
			this->chlbLightPlates->SetItemChecked(i, true);
		}

		this->cmbParity->SelectedIndex = 0;
		this->cmbStopBits->SelectedIndex = 0;
		this->cmbByteSize->SelectedIndex = 1;
		this->cmbBaudrate->SelectedIndex = 0;

		this->btnSaveLog->Visible = false;
		this->btnClearLog->Visible = false;
		this->chbLogAutoscroll->Visible = false;

		this->chlbLightPlates->SelectedIndex = 0;

		for (int i = 0; i < this->clbSubsystems->Items->Count - 1; i++)
			this->clbSubsystems->SetItemChecked(i, true);

		modbusMgr_->commands[modbusMgr_->ReadRootDebugCmd]->Enabled = false;
		this->pnlRootsDebugOut->Visible = false;

		nudChartHistory->Minimum = MyChart::MinChartHistory;

		this->lblCopyright->Text = copyright_;

		this->chartRootsPress->Size.Height = this->Height / 2;
		this->chartAirFilter->Size.Height = this->Height / 2;

		this->btnOpenPort->Tag = 1;

		light_->SetPhotoperiod(float::Parse(this->cmbConveyerPhotoperiod->Text));

		const int offsetXMin = 35;
		const int offsetXMax = 50;
		const int chartBtnCoordY = 3;
		// Bua conduct chart buttons
		this->btnChartZoomIn->Location = System::Drawing::Point(this->btnZoomReset->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartZoomOut->Location = System::Drawing::Point(this->btnChartZoomIn->Location.X + offsetXMin, chartBtnCoordY);
		this->btnAutoScroll->Location = System::Drawing::Point(this->btnChartZoomOut->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartScrollUp->Location = System::Drawing::Point(this->btnAutoScroll->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartScrollDown->Location = System::Drawing::Point(this->btnChartScrollUp->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartScrollLeft->Location = System::Drawing::Point(this->btnChartScrollDown->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartScrollRight->Location = System::Drawing::Point(this->btnChartScrollLeft->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartSave->Location = System::Drawing::Point(this->btnChartScrollRight->Location.X + offsetXMax, chartBtnCoordY);
		this->btnClearChart->Location = System::Drawing::Point(this->btnChartSave->Location.X + offsetXMax, chartBtnCoordY);
		// Bua pressure chart buttons
		this->btnChartPresZoomIn->Location = System::Drawing::Point(this->btnChartPresAutoScale->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresZoomOut->Location = System::Drawing::Point(this->btnChartPresZoomIn->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresAutoScroll->Location = System::Drawing::Point(this->btnChartPresZoomOut->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresScrollUp->Location = System::Drawing::Point(this->btnChartPresAutoScroll->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartPresScrollDown->Location = System::Drawing::Point(this->btnChartPresScrollUp->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresScrollLeft->Location = System::Drawing::Point(this->btnChartPresScrollDown->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresScrollRight->Location = System::Drawing::Point(this->btnChartPresScrollLeft->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPres1Select->Location = System::Drawing::Point(this->btnChartPresScrollRight->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartPres2Select->Location = System::Drawing::Point(this->btnChartPres1Select->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartPresSave->Location = System::Drawing::Point(this->btnChartPres2Select->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartPresClear->Location = System::Drawing::Point(this->btnChartPresSave->Location.X + offsetXMax, chartBtnCoordY);
		// Roots chart buttons
		this->btnChartRootsZoomIn->Location = System::Drawing::Point(this->btnChartRootsAutoScale->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsZoomOut->Location = System::Drawing::Point(this->btnChartRootsZoomIn->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsAutoScroll->Location = System::Drawing::Point(this->btnChartRootsZoomOut->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsScrollUp->Location = System::Drawing::Point(this->btnChartRootsAutoScroll->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartRootsScrollDown->Location = System::Drawing::Point(this->btnChartRootsScrollUp->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsScrollLeft->Location = System::Drawing::Point(this->btnChartRootsScrollDown->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsScrollRight->Location = System::Drawing::Point(this->btnChartRootsScrollLeft->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSelect1->Location = System::Drawing::Point(this->btnChartRootsScrollRight->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartRootsSelect2->Location = System::Drawing::Point(this->btnChartRootsSelect1->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSelect3->Location = System::Drawing::Point(this->btnChartRootsSelect2->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSelect4->Location = System::Drawing::Point(this->btnChartRootsSelect3->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSelect5->Location = System::Drawing::Point(this->btnChartRootsSelect4->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSelect6->Location = System::Drawing::Point(this->btnChartRootsSelect5->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartRootsSave->Location = System::Drawing::Point(this->btnChartRootsSelect6->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartRootsClear->Location = System::Drawing::Point(this->btnChartRootsSave->Location.X + offsetXMax, chartBtnCoordY);
		// AirFilter chart buttons
		this->btnChartAirFilterZoomIn->Location = System::Drawing::Point(this->btnChartAirFilterAutoScale->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterZoomOut->Location = System::Drawing::Point(this->btnChartAirFilterZoomIn->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterAutoScroll->Location = System::Drawing::Point(this->btnChartAirFilterZoomOut->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterScrollUp->Location = System::Drawing::Point(this->btnChartAirFilterAutoScroll->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartAirFilterScrollDown->Location = System::Drawing::Point(this->btnChartAirFilterScrollUp->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterScrollLeft->Location = System::Drawing::Point(this->btnChartAirFilterScrollDown->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterScrollRight->Location = System::Drawing::Point(this->btnChartAirFilterScrollLeft->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterSelect1->Location = System::Drawing::Point(this->btnChartAirFilterScrollRight->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartAirFilterSelect2->Location = System::Drawing::Point(this->btnChartAirFilterSelect1->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterSelect3->Location = System::Drawing::Point(this->btnChartAirFilterSelect2->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterSelect4->Location = System::Drawing::Point(this->btnChartAirFilterSelect3->Location.X + offsetXMin, chartBtnCoordY);
		this->btnChartAirFilterSave->Location = System::Drawing::Point(this->btnChartAirFilterSelect4->Location.X + offsetXMax, chartBtnCoordY);
		this->btnChartAirFilterClear->Location = System::Drawing::Point(this->btnChartAirFilterSave->Location.X + offsetXMax, chartBtnCoordY);
	}

	private: void SetTooltips()
	{
		SetTooltipGeneral();
		SetTooltipCharts();
		UpdateDateTimeTooltip();
	}

	private: void SetTooltipGeneral()
	{
		this->toolTipMain->SetToolTip(this->pbxVtcBanner, "Программа управления космической оранжереей Витацикл-Т");
		this->toolTipMain->SetToolTip(this->pbxBuaBoard, "Блок Увлажнения и Аэрации");
		this->toolTipMain->SetToolTip(this->pbxRootsBoard, "Блок Корневых Модулей");
		this->toolTipMain->SetToolTip(this->pbxLightBoard, "Блок Освещения и вентиляции");
		this->toolTipMain->SetToolTip(this->pbxConveyerBoard, "Управление Конвейером");
		this->toolTipMain->SetToolTip(this->pbxSettingsBoard, "Настройки параметров системы");
		this->toolTipMain->SetToolTip(this->lblCopyright, copyright_);
	}

	private: void SetTooltipCharts()
	{
		this->toolTipMain->SetToolTip(this->nudChartHistory, "История показаний графика, кол-во точек");
		// Chart Bua Conduct
		this->toolTipMain->SetToolTip(this->btnZoomReset, "Автоматически масштабировать");
		this->toolTipMain->SetToolTip(this->btnChartZoomIn, "Увеличить масштаб");
		this->toolTipMain->SetToolTip(this->btnChartZoomOut, "Уменьшить масштаб");
		this->toolTipMain->SetToolTip(this->btnAutoScroll, "Автопрокрутка");
		this->toolTipMain->SetToolTip(this->btnChartScrollUp, "Прокрутить вверх");
		this->toolTipMain->SetToolTip(this->btnChartScrollDown, "Прокрутить вниз");
		this->toolTipMain->SetToolTip(this->btnChartScrollLeft, "Прокрутить влево");
		this->toolTipMain->SetToolTip(this->btnChartScrollRight, "Прокрутить вправо");
		this->toolTipMain->SetToolTip(this->btnChartSave, "Сохранить график в файл");
		this->toolTipMain->SetToolTip(this->btnClearChart, "Очистить график");
		// Chart Bua Pressures
		this->toolTipMain->SetToolTip(this->btnChartPresAutoScale, "Автоматически масштабировать");
		this->toolTipMain->SetToolTip(this->btnChartPresZoomIn, "Увеличить масштаб");
		this->toolTipMain->SetToolTip(this->btnChartPresZoomOut, "Уменьшить масштаб");
		this->toolTipMain->SetToolTip(this->btnChartPresAutoScroll, "Автопрокрутка");
		this->toolTipMain->SetToolTip(this->btnChartPresScrollUp, "Прокрутить вверх");
		this->toolTipMain->SetToolTip(this->btnChartPresScrollDown, "Прокрутить вниз");
		this->toolTipMain->SetToolTip(this->btnChartPresScrollLeft, "Прокрутить влево");
		this->toolTipMain->SetToolTip(this->btnChartPresScrollRight, "Прокрутить вправо");
		this->toolTipMain->SetToolTip(this->btnChartPres1Select, "Показать/скрыть кривую ДД1");
		this->toolTipMain->SetToolTip(this->btnChartPres2Select, "Показать/скрыть кривую ДД2");
		this->toolTipMain->SetToolTip(this->btnChartPresSave, "Сохранить график в файл");
		this->toolTipMain->SetToolTip(this->btnChartPresClear, "Очистить график");
		// Chart Roots
		this->toolTipMain->SetToolTip(this->btnChartRootsAutoScale, "Автоматически масштабировать");
		this->toolTipMain->SetToolTip(this->btnChartRootsZoomIn, "Увеличить масштаб");
		this->toolTipMain->SetToolTip(this->btnChartRootsZoomOut, "Уменьшить масштаб");
		this->toolTipMain->SetToolTip(this->btnChartRootsAutoScroll, "Автопрокрутка");
		this->toolTipMain->SetToolTip(this->btnChartRootsScrollUp, "Прокрутить вверх");
		this->toolTipMain->SetToolTip(this->btnChartRootsScrollDown, "Прокрутить вниз");
		this->toolTipMain->SetToolTip(this->btnChartRootsScrollLeft, "Прокрутить влево");
		this->toolTipMain->SetToolTip(this->btnChartRootsScrollRight, "Прокрутить вправо");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect1, "Показать/скрыть кривую ДД1");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect2, "Показать/скрыть кривую ДД2");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect3, "Показать/скрыть кривую ДД3");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect4, "Показать/скрыть кривую ДД4");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect5, "Показать/скрыть кривую ДД5");
		this->toolTipMain->SetToolTip(this->btnChartRootsSelect6, "Показать/скрыть кривую ДД6");
		this->toolTipMain->SetToolTip(this->btnChartRootsSave, "Сохранить график в файл");
		this->toolTipMain->SetToolTip(this->btnChartRootsClear, "Очистить график");
	}

	private: void InitializeChart()
	{
		chartHistoryValue_ = this->nudChartHistory->Value;

		chartCond_ = new MyChart();
		chartPress_ = new MyChart(this->chartPressure->Series->Count);
		chartRoots_ = new MyChart(this->chartRootsPress->Series->Count);
		chartAirFilter_ = new MyChart(this->chartAirFilter->Series->Count);

		rootsSeriesPress1 = this->chartRootsPress->Series["Press1"];
		rootsSeriesPress2 = this->chartRootsPress->Series["Press2"];
		rootsSeriesPress3 = this->chartRootsPress->Series["Press3"];
		rootsSeriesPress4 = this->chartRootsPress->Series["Press4"];
		rootsSeriesPress5 = this->chartRootsPress->Series["Press5"];
		rootsSeriesPress6 = this->chartRootsPress->Series["Press6"];
		rootsSeriesFlowRate1 = this->chartRootsPress->Series["FlowRateMs1"];
		rootsSeriesFlowRate2 = this->chartRootsPress->Series["FlowRateMs2"];
		rootsSeriesFlowRate3 = this->chartRootsPress->Series["FlowRateMs3"];
		rootsSeriesFlowRate4 = this->chartRootsPress->Series["FlowRateMs4"];
		rootsSeriesFlowRate5 = this->chartRootsPress->Series["FlowRateMs5"];
		rootsSeriesFlowRate6 = this->chartRootsPress->Series["FlowRateMs6"];
		buaSeriesConduct = this->chartConduct->Series["SeriesConduct"];
		buaSeriesPress1 = this->chartPressure->Series["BuaSeriesPress1"];
		buaSeriesPress2 = this->chartPressure->Series["BuaSeriesPress2"];
		airFilterSeries1 = this->chartAirFilter->Series["AirFilterSeries1"];
		airFilterSeries2 = this->chartAirFilter->Series["AirFilterSeries2"];
		airFilterSeries3 = this->chartAirFilter->Series["AirFilterSeries3"];
		airFilterSeries4 = this->chartAirFilter->Series["AirFilterSeries4"];

		SetColorCharts();
		SetBuaChartBtnParams();
		SetRootsChartBtnParams();
		SetAirFilterChartBtnParams();
		SetAxisFormat();
		DrawDemoCharts();
	}

	private: void SetColorCharts()
	{
		if (chartCond_->IsAutoScroll)
			this->btnAutoScroll->BackColor = Color::PaleGreen;

		if (chartPress_->IsAutoScroll)
			this->btnChartPresAutoScroll->BackColor = Color::PaleGreen;

		if (chartRoots_->IsAutoScroll)
			this->btnChartRootsAutoScroll->BackColor = Color::PaleGreen;

		if (chartAirFilter_->IsAutoScroll)
			this->btnChartAirFilterAutoScroll->BackColor = Color::PaleGreen;
	}

	private: void SetBuaChartBtnParams()
	{
		SetBuaChartBtnColor();
		SetBuaChartBtnTags(1);
	}

	private: void SetRootsChartBtnParams()
	{
		SetRootsChartBtnColor();
		SetRootsChartBtnTags(1);
	}

	private: void SetAirFilterChartBtnParams()
	{
		SetAirFilterChartBtnColor();
		SetAirFilterChartBtnTags(1);
	}

	private: void ResetBuaChartBtnParams()
	{
		ResetBuaChartBtnColor();
		SetBuaChartBtnTags(0);
	}

	private: void ResetRootsChartBtnParams()
	{
		ResetRootsChartBtnColor();
		SetRootsChartBtnTags(0);
	}

	private: void ResetAirFilterChartBtnParams()
	{
		ResetAirFilterChartBtnColor();
		SetAirFilterChartBtnTags(0);
	}

	private: void SetBuaChartBtnTags(int value)
	{
		this->btnChartPres1Select->Tag = value;
		this->btnChartPres2Select->Tag = value;
	}

	private: void SetRootsChartBtnTags(int value)
	{
		this->btnChartRootsSelect1->Tag = value;
		this->btnChartRootsSelect2->Tag = value;
		this->btnChartRootsSelect3->Tag = value;
		this->btnChartRootsSelect4->Tag = value;
		this->btnChartRootsSelect5->Tag = value;
		this->btnChartRootsSelect6->Tag = value;
	}

	private: void SetAirFilterChartBtnTags(int value)
	{
		this->btnChartAirFilterSelect1->Tag = value;
		this->btnChartAirFilterSelect2->Tag = value;
		this->btnChartAirFilterSelect3->Tag = value;
		this->btnChartAirFilterSelect4->Tag = value;
	}

	private: void SetBuaChartBtnColor()
	{
		this->btnChartPres1Select->BackColor = Color::PaleGreen;
		this->btnChartPres2Select->BackColor = Color::PaleGreen;
		this->btnChartPres1Select->ForeColor = Color::LimeGreen;
		this->btnChartPres2Select->ForeColor = Color::RoyalBlue;
	}

	private: void SetRootsChartBtnColor()
	{
		this->btnChartRootsSelect1->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect1->ForeColor = Color::RoyalBlue;
		this->btnChartRootsSelect2->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect2->ForeColor = Color::LimeGreen;
		this->btnChartRootsSelect3->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect3->ForeColor = Color::Tomato;
		this->btnChartRootsSelect4->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect4->ForeColor = Color::Goldenrod;
		this->btnChartRootsSelect5->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect5->ForeColor = Color::MediumTurquoise;
		this->btnChartRootsSelect6->BackColor = Color::PaleGreen;
		this->btnChartRootsSelect6->ForeColor = Color::DarkOrchid;
	}

	private: void SetAirFilterChartBtnColor()
	{
		this->btnChartAirFilterSelect1->BackColor = Color::PaleGreen;
		this->btnChartAirFilterSelect1->ForeColor = Color::Tomato;
		this->btnChartAirFilterSelect2->BackColor = Color::PaleGreen;
		this->btnChartAirFilterSelect2->ForeColor = Color::DodgerBlue;
		this->btnChartAirFilterSelect3->BackColor = Color::PaleGreen;
		this->btnChartAirFilterSelect3->ForeColor = Color::Orange;
		this->btnChartAirFilterSelect4->BackColor = Color::PaleGreen;
		this->btnChartAirFilterSelect4->ForeColor = Color::MediumTurquoise;
	}

	private: void ResetBuaChartBtnColor()
	{
		this->btnChartPres1Select->ResetBackColor();
		this->btnChartPres2Select->ResetBackColor();
		this->btnChartPres1Select->ForeColor = Color::LightGray;
		this->btnChartPres2Select->ForeColor = Color::LightGray;
	}

	private: void ResetRootsChartBtnColor()
	{
		this->btnChartRootsSelect1->ResetBackColor();
		this->btnChartRootsSelect2->ResetBackColor();
		this->btnChartRootsSelect3->ResetBackColor();
		this->btnChartRootsSelect4->ResetBackColor();
		this->btnChartRootsSelect5->ResetBackColor();
		this->btnChartRootsSelect6->ResetBackColor();
		this->btnChartRootsSelect1->ForeColor = Color::LightGray;
		this->btnChartRootsSelect2->ForeColor = Color::LightGray;
		this->btnChartRootsSelect3->ForeColor = Color::LightGray;
		this->btnChartRootsSelect4->ForeColor = Color::LightGray;
		this->btnChartRootsSelect5->ForeColor = Color::LightGray;
		this->btnChartRootsSelect6->ForeColor = Color::LightGray;
	}

	private: void ResetAirFilterChartBtnColor()
	{
		this->btnChartAirFilterSelect1->ResetBackColor();
		this->btnChartAirFilterSelect2->ResetBackColor();
		this->btnChartAirFilterSelect3->ResetBackColor();
		this->btnChartAirFilterSelect4->ResetBackColor();
		this->btnChartAirFilterSelect1->ForeColor = Color::LightGray;
		this->btnChartAirFilterSelect2->ForeColor = Color::LightGray;
		this->btnChartAirFilterSelect3->ForeColor = Color::LightGray;
		this->btnChartAirFilterSelect4->ForeColor = Color::LightGray;
	}

	private: void SetAxisFormat()
	{
		this->chartConduct->ChartAreas[0]->AxisX->LabelStyle->Format = "HH:mm:ss";
		this->chartPressure->ChartAreas[0]->AxisX->LabelStyle->Format = "HH:mm:ss";
		this->chartRootsPress->ChartAreas[0]->AxisX->LabelStyle->Format = "HH:mm:ss";
		this->chartAirFilter->ChartAreas[0]->AxisX->LabelStyle->Format = "HH:mm:ss";
	}

	private: void DrawDemoCharts()
	{
		chartCond_->DrawDemoPlot(buaSeriesConduct);
		chartPress_->DrawDemoPlot(buaSeriesPress1);
		chartPress_->DrawDemoPlot(buaSeriesPress2, 3);
		chartRoots_->DrawDemoPlot(rootsSeriesPress1, 2);
		chartRoots_->DrawDemoPlot(rootsSeriesPress2, 3);
		chartRoots_->DrawDemoPlot(rootsSeriesPress3, 4);
		chartRoots_->DrawDemoPlot(rootsSeriesPress4, 5);
		chartRoots_->DrawDemoPlot(rootsSeriesPress5, 6);
		chartRoots_->DrawDemoPlot(rootsSeriesPress6, 7);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate1, 8);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate2, 9);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate3, 10);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate4, 11);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate5, 12);
		chartRoots_->DrawDemoPlot(rootsSeriesFlowRate6, 13);
		chartAirFilter_->DrawDemoPlot(airFilterSeries1, 8);
		chartAirFilter_->DrawDemoPlot(airFilterSeries2, 9);
		chartAirFilter_->DrawDemoPlot(airFilterSeries3, 10);
		chartAirFilter_->DrawDemoPlot(airFilterSeries4, 11);
	}

	private: void BuaInitialize()
	{
		plCalibr_ = new PiecewiseLinearCalibrator(
			{ 286.0, 644.0, 735.0, 769.0, 794.0 },
			{ 105.6, 466.7, 914.7, 1274.0, 1846.0 });

		SetBuaAddresses();
		SetBuaStates();

		bua_->SetConductHi((int)this->nudHiThreshold->Value);
		bua_->SetConductLo((int)this->nudLoThreshold->Value);
	}

	private: void SetBuaAddresses()
	{
		bua_->SetValveAddress(bua_->Valve1, VtcRegisters::buaValve1Stt);
		bua_->SetValveAddress(bua_->Valve2, VtcRegisters::buaValve2Stt);
		bua_->SetValveAddress(bua_->Valve3, VtcRegisters::buaValve3Stt);
		bua_->SetValveAddress(bua_->Valve4, VtcRegisters::buaValve4Stt);

		bua_->SetPumpAddress(bua_->Pump1, VtcRegisters::buaPump1Stt);
		bua_->SetPumpAddress(bua_->Pump2, VtcRegisters::buaPump2Stt);
		bua_->SetPumpAddress(bua_->Pump3, VtcRegisters::buaPump3Stt);
		bua_->SetPumpAddress(bua_->Pump4, VtcRegisters::buaPump4Stt);
		bua_->SetPumpAddress(bua_->Pump5, VtcRegisters::buaPump5Stt);
	}

	private: void SetBuaStates()
	{
		for (int i = 0; i < bua_->MaxValves; i++)
			bua_->SetValveState(i, 0);

		for (int i = 0; i < bua_->MaxPumps; i++)
			bua_->SetPumpState(i, 0);
	}

	private: void RootsInitialize()
	{
		SetRootsAddresses();
		SetRootsStates();
	}

	private: void SetRootsAddresses()
	{
		roots_->SetValveAddress(roots_->Valve1, VtcRegisters::rootsValv1Stt);
		roots_->SetValveAddress(roots_->Valve2, VtcRegisters::rootsValv2Stt);
		roots_->SetValveAddress(roots_->Valve3, VtcRegisters::rootsValv3Stt);
		roots_->SetValveAddress(roots_->Valve4, VtcRegisters::rootsValv4Stt);
		roots_->SetValveAddress(roots_->Valve5, VtcRegisters::rootsValv5Stt);
		roots_->SetValveAddress(roots_->Valve6, VtcRegisters::rootsValv6Stt);

		roots_->SetPumpAddress(roots_->Pump1, VtcRegisters::rootsPump1Stt);
		roots_->SetPumpAddress(roots_->Pump2, VtcRegisters::rootsPump2Stt);
		roots_->SetPumpAddress(roots_->Pump3, VtcRegisters::rootsPump3Stt);
		roots_->SetPumpAddress(roots_->Pump4, VtcRegisters::rootsPump4Stt);
		roots_->SetPumpAddress(roots_->Pump5, VtcRegisters::rootsPump5Stt);
		roots_->SetPumpAddress(roots_->Pump6, VtcRegisters::rootsPump6Stt);
	}

	private: void SetRootsStates()
	{
		for (int i = 0; i < roots_->MaxValves; i++)
			roots_->SetValveState(i, 0);

		for (int i = 0; i < roots_->MaxPumps; i++)
			roots_->SetPumpState(i, 0);
	}

	private: void LightInitialize()
	{
		//for (int i = 0; i < light_->LightMaxAddress; i++)
		//	light_->SetRedEnabledFlags(i, true);
	}

	private: void ModbusInitialize()
	{
		modbusMgr_ = gcnew ModbusManager();
		modbusMgr_->OnValueRead += gcnew UpdateValueDelegate(this, &MainForm::OnValueRead);
		modbusMgr_->OnLog += gcnew LogDelegate(this, &MainForm::LogMessage);
	}

	private: void ConveyerInitialize()
	{
		conveyer_ = gcnew Conveyer(modbusMgr_, gcnew LogDelegate(this, &MainForm::LogMessage), roots_, bua_, light_);
		conveyer_->OnLog += gcnew LogDelegate(this, &MainForm::LogMessage);
	}

	private: void TimerInitialize()
	{
		this->timDateTime->Interval = 1000;
		this->timDateTime->Enabled = true;
	}

	private: void InactiveUartParams(bool flag)
	{
		this->cmbPorts->Enabled = flag;
		this->cmbBaudrate->Enabled = flag;
		this->cmbByteSize->Enabled = flag;
		this->cmbParity->Enabled = flag;
		this->cmbStopBits->Enabled = flag;
		this->btnOpenPort->Enabled = flag;
		this->btnClosePort->Enabled = !flag;
		this->nudPollPeriod->Enabled = flag;
	}

	private: void EnableConveyerRootsSelection(bool state)
	{
		this->chbRoot1Enable->Enabled = state;
		this->chbRoot2Enable->Enabled = state;
		this->chbRoot3Enable->Enabled = state;
		this->chbRoot4Enable->Enabled = state;
		this->chbRoot5Enable->Enabled = state;
		this->chbRoot6Enable->Enabled = state;
	}

	private: void FontInitialize()
	{
		fontCollectionBold_ = gcnew PrivateFontCollection();
		fontCollectionRegular_ = gcnew PrivateFontCollection();
		fontCollectionNarrow_ = gcnew PrivateFontCollection();
		tempFontFiles_ = gcnew System::Collections::Generic::List<String^>();

		LoadAllFontFaces();
		LoadCustomFonts();
	}

	private: void LoadAllFontFaces()
	{
		AddFontFromResource(fontCollectionRegular_, "pts55f.ttf");
		AddFontFromResource(fontCollectionBold_, "pts75f.ttf");
		AddFontFromResource(fontCollectionNarrow_, "ptn57f.ttf");
	}

	private: void AddFontFromResource(PrivateFontCollection^ fontCollection, String^ resourceName)
	{
		System::IO::Stream^ stream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(resourceName);

		if (stream == nullptr)
			throw gcnew Exception("Ресурс " + resourceName + " не найден");

		array<Byte>^ fontData = gcnew array<Byte>(stream->Length);
		stream->Read(fontData, 0, (int)stream->Length);
		stream->Close();

		String^ tempFile = Path::GetTempFileName() + ".ttf";
		File::WriteAllBytes(tempFile, fontData);

		fontCollection->AddFontFile(tempFile);

		if (fontCollection->Families->Length == 0)
			throw gcnew Exception("Не удалось загрузить шрифт из временного файла!");

		tempFontFiles_->Add(tempFile);
	}

	private: System::Drawing::Font^ LoadFontFromCollection(PrivateFontCollection^ collection, float size, System::Drawing::FontStyle style)
	{
		return gcnew System::Drawing::Font(collection->Families[0], size, style);
	}

	private: void LoadCustomFonts()
	{
		try
		{
			System::Drawing::Font^ ptSans16 = LoadFontFromCollection(fontCollectionRegular_, 16.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSans26 = LoadFontFromCollection(fontCollectionRegular_, 26.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSansNarrow12 = LoadFontFromCollection(fontCollectionNarrow_, 12.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSansNarrow14 = LoadFontFromCollection(fontCollectionNarrow_, 14.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSansBold12 = LoadFontFromCollection(fontCollectionBold_, 12.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSansBold16 = LoadFontFromCollection(fontCollectionBold_, 16.0f, FontStyle::Regular);
			System::Drawing::Font^ ptSansBold32 = LoadFontFromCollection(fontCollectionBold_, 32.0f, FontStyle::Regular);

			this->lblShortCondLabel->Font = ptSansNarrow14;
			this->lblShortRootTempLabel->Font = ptSansNarrow14;
			this->lblShortCond->Font = ptSans26;
			this->lblShortRootTemp->Font = ptSans26;
			this->lblDescription->Font = ptSans16;
			this->lblVersion->Font = ptSansNarrow12;
			this->lblCopyrightShow->Font = ptSansNarrow12;
			this->lblDate->Font = ptSans16;
			this->lblTime->Font = ptSansBold32;
			this->lblBuaTitle->Font = ptSansBold16;
			this->lblRootsTitle->Font = ptSansBold16;
			this->lblConveyerTitle->Font = ptSansBold16;
			this->lblConveyerStatus->Font = ptSansBold16;
			this->lblConveyerBua->Font = ptSansBold16;
			this->chbRoot1Enable->Font = ptSansBold16;
			this->chbRoot2Enable->Font = ptSansBold16;
			this->chbRoot3Enable->Font = ptSansBold16;
			this->chbRoot4Enable->Font = ptSansBold16;
			this->chbRoot5Enable->Font = ptSansBold16;
			this->chbRoot6Enable->Font = ptSansBold16;
			this->lblConveyerLight->Font = ptSansBold16;
			this->lblConveyerBuaStatus->Font = ptSansBold16;
			this->lblConveyerRoot1Status->Font = ptSansBold16;
			this->lblConveyerRoot2Status->Font = ptSansBold16;
			this->lblConveyerRoot3Status->Font = ptSansBold16;
			this->lblConveyerRoot4Status->Font = ptSansBold16;
			this->lblConveyerRoot5Status->Font = ptSansBold16;
			this->lblConveyerRoot6Status->Font = ptSansBold16;
			this->lblConveyerLightStatus->Font = ptSansBold16;
			this->lblConveyerPhotoperiod->Font = ptSansBold12;
			this->chbLogAutoscroll->Font = ptSansNarrow12;
			this->lblConductometerPu->Font = ptSansNarrow12;
			this->lblRootsPosition->Font = ptSansNarrow12;
			this->lblConveyerPhotoperiodSpec->Font = ptSansNarrow12;
			this->lblAirFilterTemperature->Font = ptSansNarrow12;
			this->lblAirFilterHumidity->Font = ptSansNarrow12;
			this->lblAirFilterTitle->Font = ptSansBold12;
			this->lblRootsTemperature->Font = ptSansNarrow12;
			this->lblRootsHumidity->Font = ptSansNarrow12;
			this->lblFanBlowEnable->Font = ptSansNarrow12;
			this->lblVersion->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblCopyrightShow->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblDate->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblTime->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblBuaTitle->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblRootsTitle->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerTitle->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerStatus->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerBua->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot1Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot2Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot3Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot4Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot5Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbRoot6Enable->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerLight->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerBuaStatus->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot1Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot2Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot3Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot4Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot5Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerRoot6Status->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerLightStatus->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblRootsPosition->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerPhotoperiod->ForeColor = System::Drawing::SystemColors::GrayText;
			this->chbLogAutoscroll->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConductometerPu->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblConveyerPhotoperiodSpec->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblAirFilterTemperature->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblAirFilterHumidity->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblAirFilterTitle->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblRootsTemperature->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblRootsHumidity->ForeColor = System::Drawing::SystemColors::GrayText;
			this->lblFanBlowEnable->ForeColor = System::Drawing::SystemColors::GrayText;
		}
		catch (Exception^ ex)
		{
			ShowInfo("Error loading font: " + ex->Message);
		}
	}

	private: void ReleaseFont()
	{
		fontCollectionBold_ = nullptr;
		fontCollectionRegular_ = nullptr;
		fontCollectionNarrow_ = nullptr;

		GC::Collect();
		GC::WaitForPendingFinalizers();

		for each (String ^ file in tempFontFiles_)
		{
			if (File::Exists(file))
			{
				try
				{
					File::Delete(file);
				}
				catch (...) {}
			}
		}

		tempFontFiles_->Clear();
	}

	private: void ShowLoadResources()
	{
		array<String^>^ resNames = Assembly::GetExecutingAssembly()->GetManifestResourceNames();
		String^ allResources = String::Join("\n", resNames);

		ShowInfo("Loaded resources:");
		ShowInfo(allResources);
		ShowInfo("");
	}

	private: BYTE GetParity(int index)
	{
		switch (index)
		{
		case 0: return NOPARITY;
		case 1: return ODDPARITY;
		case 2: return EVENPARITY;
		default: return EVENPARITY;
		}
	}

	private: BYTE GetStopBits(int index)
	{
		switch (index)
		{
		case 0: return ONESTOPBIT;
		case 1: return TWOSTOPBITS;
		default: return ONESTOPBIT;
		}
	}

	private: void ClearAllChars()
	{
		chartCond_->ChartClear(this->chartConduct);
		chartPress_->ChartClear(this->chartPressure);
		chartRoots_->ChartClear(this->chartRootsPress);
		chartAirFilter_->ChartClear(this->chartAirFilter);
	}

	private: System::Void btnOpenPort_Click(System::Object^ sender, System::EventArgs^ e)
	{
		String^ portName = this->cmbPorts->SelectedItem->ToString();
		DWORD baudRate = mStringToDword(this->cmbBaudrate->SelectedItem->ToString());
		BYTE parity = GetParity(this->cmbParity->SelectedIndex);
		BYTE byteSize = Convert::ToByte(this->cmbByteSize->SelectedItem->ToString());
		BYTE stopBits = GetStopBits(this->cmbStopBits->SelectedIndex);

		if (!modbusMgr_->Initialize(portName, baudRate, parity, byteSize, stopBits))
		{
			LogMessage("Can't open port: " + portName + "\n");
			return;
		}

		LogMessage("Com port initialized...");

		if (safe_cast<int>(this->btnOpenPort->Tag) == 1)
		{
			ClearAllChars();
			this->btnOpenPort->Tag = 0;
		}

		int pollPeriod = (int)this->nudPollPeriod->Value;

		modbusMgr_->StartPolling(pollPeriod);

		InactiveUartParams(false);

		LogMessage("Start Polling on port " + portName);
	}

	private: System::Void btnClosePort_Click(System::Object^ sender, System::EventArgs^ e)
	{
		StopConveyer();

		conveyer_->Abort();
		modbusMgr_->StopPolling();

		InactiveUartParams(true);

		LogMessage("Stop polling OK!");
	}

	private: System::Void btnExit_Click(System::Object^ sender, System::EventArgs^ e)
	{
		conveyer_->Abort();
		modbusMgr_->StopPolling();
		Close();
	}

	private: System::Void btnClearLog_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->rtbLog->Clear();
		this->rtbLog->ClearUndo();
		Logger::logLength = 0;
		ShowGreeting();
	}

	private: void EnableWriteCommand(int num, int value)
	{
		modbusMgr_->commands[num]->Value = value;
		modbusMgr_->commands[num]->Enabled = true;
	}

	private: void ClickValve(Actuator* device, int valveNumber, int cmdNum)
	{
		if (modbusMgr_->IsPollingActive())
		{
			int valveStatus = device->GetValveState(valveNumber);
			int valveAddress = device->GetValveAddress(valveNumber);
			int setState = 0;

			valveStatus == 0 ? setState = 1 : setState = 0;

			EnableWriteCommand(cmdNum, setState);

			LogMessage("Click valve " + valveNumber + ": state = " + valveStatus +
				", register = " + valveAddress + ", set state to " + setState);
		}
	}

	private: void ClickPump(Actuator* device, int pumpNumber, int cmdNum)
	{
		if (modbusMgr_->IsPollingActive())
		{
			int pumpStatus = device->GetPumpState(pumpNumber);
			int pumpAddress = device->GetPumpAddress(pumpNumber);
			int setState = 0;

			pumpStatus == 0 ? setState = 1 : setState = 0;

			EnableWriteCommand(cmdNum, setState);

			LogMessage("Click pump " + pumpNumber + ": state = " + pumpStatus +
				", register = " + pumpAddress + ", set state to " + setState);
		}
	}

	private: System::Void V1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(bua_, bua_->Valve1, modbusMgr_->WriteBuaValve1Cmd);
	}

	private: System::Void V2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(bua_, bua_->Valve2, modbusMgr_->WriteBuaValve2Cmd);
	}

	private: System::Void V3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(bua_, bua_->Valve3, modbusMgr_->WriteBuaValve3Cmd);
	}

	private: System::Void V4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(bua_, bua_->Valve4, modbusMgr_->WriteBuaValve4Cmd);
	}

	private: System::Void N1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(bua_, bua_->Pump1, modbusMgr_->WriteBuaPump1Cmd);
	}

	private: System::Void N2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(bua_, bua_->Pump2, modbusMgr_->WriteBuaPump2Cmd);
	}

	private: System::Void N3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(bua_, bua_->Pump3, modbusMgr_->WriteBuaPump3Cmd);
	}

	private: System::Void N4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(bua_, bua_->Pump4, modbusMgr_->WriteBuaPump4Cmd);
	}

	private: System::Void N5_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(bua_, bua_->Pump5, modbusMgr_->WriteBuaPump5Cmd);
	}

	private: void BuaValuesRead(int parId, String^ data)
	{
		switch (parId)
		{
		case(VtcRegisters::buaCond): UpdateCondData(this->tbxConductometer, data, buaSeriesConduct); break;
		case(VtcRegisters::buaPres1): UpdateBuaData(1, this->tbxPressure1, data, buaSeriesPress2); break;
		case(VtcRegisters::buaPres2): UpdateBuaData(2, this->tbxPressure2, data, buaSeriesPress1); break;
		case(VtcRegisters::buaPump1Stt): UpdatePumpBtn(data, bua_, &bua_->Pump1, this->Pump1); break;
		case(VtcRegisters::buaPump2Stt): UpdatePumpBtn(data, bua_, &bua_->Pump2, this->Pump2); break;
		case(VtcRegisters::buaPump3Stt): UpdatePumpBtn(data, bua_, &bua_->Pump3, this->Pump3); break;
		case(VtcRegisters::buaPump4Stt): UpdatePumpBtn(data, bua_, &bua_->Pump4, this->Pump4); break;
		case(VtcRegisters::buaPump5Stt): UpdatePumpBtn(data, bua_, &bua_->Pump5, this->Pump5); break;
		case(VtcRegisters::buaValve1Stt): UpdateValveBtn(data, bua_, &bua_->Valve1, this->Valve1); break;
		case(VtcRegisters::buaValve2Stt): UpdateValveBtn(data, bua_, &bua_->Valve2, this->Valve2); break;
		case(VtcRegisters::buaValve3Stt): UpdateValveBtn(data, bua_, &bua_->Valve3, this->Valve3); break;
		case(VtcRegisters::buaValve4Stt): UpdateValveBtn(data, bua_, &bua_->Valve4, this->Valve4); break;
		case(VtcRegisters::buaPipelineStt): UpdateMakeWaterButtonState(this->btnMixWater, data); break;
		default: break;
		}

		this->lblDataPoint->Text = String::Join("; ",
			buaSeriesPress1->Points->Count.ToString(), buaSeriesPress2->Points->Count.ToString(),
			buaSeriesConduct->Points->Count.ToString()); // DEBUG: For DEBUG - Chart points count comparsion
	}

	private: void LightValuesRead(int parId, String^ data)
	{
		switch (parId)
		{
		case(1): UpdateLightState(data, light_->sWhiteEnabled, this->tbWhiteLightRaw, this->trbWhiteLight, this->btnWhiteEnable, light_->sWhiteEditFlag); break;
		case(2): UpdateLightState(data, light_->sRedEnabled, this->tbRedLightRaw, this->trbRedLight, this->btnRedEnable, light_->sRedEditFlag); break;
		case(3): UpdateFanBlowState(data); break;
		case(4): tbTemp1->Text = data; break;
		case(5): tbTemp2->Text = data; break;
		default: break;
		}
	}

	private: void RootsValuesRead(int parId, String^ data)
	{
		switch (parId)
		{
		case(VtcRegisters::rootsPress1):
			UpdateDataRoot(1, this->tbxRootPS1, data, rootsSeriesPress1);
			UpdateFlowRate(1, rootsSeriesFlowRate1);
			break; // FIXIT: Может создать объект rootModuleN и из него вытаскивать данные??
		case(VtcRegisters::rootsValv1Stt): UpdateValveBtn(data, roots_, &roots_->Valve1, this->btnRootValve1); break; // ...тогда вызов был бы: UpdateData(rootModule1);
		case(VtcRegisters::rootsPump1Stt): UpdatePumpBtn(data, roots_, &roots_->Pump1, this->btnRootPump1); break;
		case(VtcRegisters::rootsPress2):
			UpdateDataRoot(2, this->tbxRootPS2, data, rootsSeriesPress2);
			UpdateFlowRate(2, rootsSeriesFlowRate2);
			break;
		case(VtcRegisters::rootsValv2Stt): UpdateValveBtn(data, roots_, &roots_->Valve2, this->btnRootValve2); break;
		case(VtcRegisters::rootsPump2Stt): UpdatePumpBtn(data, roots_, &roots_->Pump2, this->btnRootPump2); break;
		case(VtcRegisters::rootsPress3):
			UpdateDataRoot(3, this->tbxRootPS3, data, rootsSeriesPress3);
			UpdateFlowRate(3, rootsSeriesFlowRate3);
			break;
		case(VtcRegisters::rootsValv3Stt): UpdateValveBtn(data, roots_, &roots_->Valve3, this->btnRootValve3); break;
		case(VtcRegisters::rootsPump3Stt): UpdatePumpBtn(data, roots_, &roots_->Pump3, this->btnRootPump3); break;
		case(VtcRegisters::rootsPress4):
			UpdateDataRoot(4, this->tbxRootPS4, data, rootsSeriesPress4);
			UpdateFlowRate(4, rootsSeriesFlowRate4);
			break;
		case(VtcRegisters::rootsValv4Stt): UpdateValveBtn(data, roots_, &roots_->Valve4, this->btnRootValve4); break;
		case(VtcRegisters::rootsPump4Stt): UpdatePumpBtn(data, roots_, &roots_->Pump4, this->btnRootPump4); break;
		case(VtcRegisters::rootsPress5):
			UpdateDataRoot(5, this->tbxRootPS5, data, rootsSeriesPress5);
			UpdateFlowRate(5, rootsSeriesFlowRate5);
			break;
		case(VtcRegisters::rootsValv5Stt): UpdateValveBtn(data, roots_, &roots_->Valve5, this->btnRootValve5); break;
		case(VtcRegisters::rootsPump5Stt): UpdatePumpBtn(data, roots_, &roots_->Pump5, this->btnRootPump5); break;
		case(VtcRegisters::rootsPress6):
			UpdateDataRoot(6, this->tbxRootPS6, data, rootsSeriesPress6);
			UpdateFlowRate(6, rootsSeriesFlowRate6);
			break;
		case(VtcRegisters::rootsValv6Stt): UpdateValveBtn(data, roots_, &roots_->Valve6, this->btnRootValve6); break;
		case(VtcRegisters::rootsPump6Stt): UpdatePumpBtn(data, roots_, &roots_->Pump6, this->btnRootPump6); break;
		case(VtcRegisters::rootsXCoord): UpdateBuaCoord(1, this->tbxRootsPosition, data, "X: "); break;
		case(VtcRegisters::rootsYCoord): UpdateBuaCoord(2, this->tbxRootsPosition, data, this->tbxRootsPosition->Text + "\tY: "); break;
		case(VtcRegisters::rootsZCoord): UpdateBuaCoord(3, this->tbxRootsPosition, data, this->tbxRootsPosition->Text + "\tZ: "); break;
		case(VtcRegisters::DebugOutReg1): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg1 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg2): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg2 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg3): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg3 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg4): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg4 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg5): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg5 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg6): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg6 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		case(VtcRegisters::DebugOutReg7): this->rtbDebugOut->AppendText(VtcRegisters::DebugOutReg7 + ": " + data + "\n"); break; // DEBUG: For debug out only...
		default: break;
		}

		// DEBUG: For DEBUG - Chart points count comparsion
		this->lblRootsDataPointCount->Text = String::Join("; ",
			rootsSeriesPress1->Points->Count.ToString(), rootsSeriesPress2->Points->Count.ToString(),
			rootsSeriesPress3->Points->Count.ToString(), rootsSeriesPress4->Points->Count.ToString(),
			rootsSeriesPress5->Points->Count.ToString(), rootsSeriesPress6->Points->Count.ToString(),
			rootsSeriesFlowRate1->Points->Count.ToString(), rootsSeriesFlowRate2->Points->Count.ToString(),
			rootsSeriesFlowRate3->Points->Count.ToString(), rootsSeriesFlowRate4->Points->Count.ToString(),
			rootsSeriesFlowRate5->Points->Count.ToString(), rootsSeriesFlowRate6->Points->Count.ToString(),
			airFilterSeries1->Points->Count.ToString(), airFilterSeries2->Points->Count.ToString(),
			airFilterSeries3->Points->Count.ToString(), airFilterSeries4->Points->Count.ToString()
		);
	}

	private: void UpdateFlowRate(int rootNumber, Series^ series)
	{
		UpdateChart(this->chartRootsPress, chartRoots_, roots_->GetFlowRateMs(rootNumber), series, rootNumber + 6);
	}

	private: void AirFilterValuesRead(int parId, String^ data)
	{
		switch (parId)
		{
		case(VtcRegisters::AirFilterTemperature): UpdateAirFilterTemperature(parId, this->tbxAirFilterTemperature, data, airFilterSeries3); break;
		case(VtcRegisters::AirFilterHumidity): UpdateAirFilterHumidity(parId, this->tbxAirFilterHumidity, data, airFilterSeries4); break;
		case(VtcRegisters::AirFilterFanBlower): UpdateFanBlowerState(parId, this->btnAirFilterFanBlower, data); break;
		default: break;
		}
	}

	private: void MkVmValuesRead(int parId, String^ data)
	{
		switch (parId)
		{
		case(VtcRegisters::MkVmTemperature): UpdateMkVmTemperature(1, this->tbxRootsTemperature, data, airFilterSeries1); break;
		case(VtcRegisters::MkVmHumidity): UpdateMkVmHumidity(2, this->tbxRootsHumidity, data, airFilterSeries2); break;
		default: break;
		}
	}

	private: void UpdateBuaCoord(int num, TextBox^ textBox, String^ data, String^ legend)
	{
		Int16 coord = System::Int32::Parse(data);

		bua_->SetCoord(num, coord);

		if (num == 2)
			UpdateAngle();
	}

	private: String^ GetPosition(String^ data)
	{
		Int16 position = System::Int32::Parse(data);
		return position.ToString();
	}

	private: void UpdateDataRoot(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		uint16_t pressCode;
		float pressure;

		if (uint16_t::TryParse(data, pressCode))
		{
			pressure = -5 + ((pressCode - static_cast<float>(205)) / (1023 - 205) * 5); // INFO: Convert to KiloPascal

			textBox->Text = pressure.ToString();

			roots_->SetPressure(num, pressure);
			UpdateChart(this->chartRootsPress, chartRoots_, pressure, series, num - 1);
		}
	}

	private: void UpdateAngle()
	{
		float rho = 1000.0f;
		float g = 9.8f;
		float r = 0.07f;
		int x = bua_->GetCoordX();
		int y = bua_->GetCoordY();
		float angle = 0.0f;
		float angleCoeff = 0.0f;

		x == 0 ? x = 1 : x;
		y == 0 ? y = 1 : y;

		if (x > 0 && y > 0)
			angleCoeff = 0;
		else if (x < 0 && y > 0)
			angleCoeff = 180;
		else if (x < 0 && y < 0)
			angleCoeff = 180;
		else if (x > 0 && y < 0)
			angleCoeff = 360;

		angle = (Math::Atan(static_cast<float>(y) / x) / Math::PI) * 180 + angleCoeff;
		roots_->SetRotateAngle(1, angle);

		this->tbxRootsPosition->Text = angle.ToString();
	}

	private: void UpdateBuaData(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		float pressure;
		textBox->Text = data;

		if (Single::TryParse(data, pressure))
		{
			bua_->SetPressure(num, pressure);
			UpdateChart(this->chartPressure, chartPress_, pressure, series, num - 1);
		}
	}

	private: void UpdateAirFilterHumidity(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		float value;

		if (Single::TryParse(data, value))
		{
			value = value / 100;

			textBox->Text = value.ToString();

			airFilter_->SetData(num, value);
			UpdateChart(this->chartAirFilter, chartAirFilter_, value, series, num - 1);
		}
	}

	private: void UpdateMkVmHumidity(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		float value;

		if (Single::TryParse(data, value))
		{
			value = value / 100;

			textBox->Text = value.ToString();

			mkVm_->SetData(num, value);
			UpdateChart(this->chartAirFilter, chartAirFilter_, value, series, num + 1);
		}
	}

	private: void UpdateAirFilterTemperature(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		float value;

		if (Single::TryParse(data, value))
		{
			value = value / 100 - 273.15;

			textBox->Text = value.ToString();

			airFilter_->SetData(num, value);
			UpdateChart(this->chartAirFilter, chartAirFilter_, value, series, num - 1);
		}
	}

	private: void UpdateMkVmTemperature(int num, TextBox^ textBox, String^ data, Series^ series)
	{
		float value;
		textBox->Text = data;

		if (Single::TryParse(data, value))
		{
			value = value / 100 - 273.15;

			textBox->Text = value.ToString();

			mkVm_->SetData(num, value);
			UpdateChart(this->chartAirFilter, chartAirFilter_, value, series, num + 1);
			this->lblShortRootTemp->Text = System::Math::Round(value, 0).ToString() + "°";
		}
	}

	private: void UpdateCondData(TextBox^ textBox, String^ data, Series^ series)
	{
		float cond;
		float condPu;
		textBox->Text = data;

		if (Single::TryParse(data, cond))
		{
			condPu = plCalibr_->Calibrate(cond);
			bua_->SetConduct(cond);
			UpdateChart(this->chartConduct, chartCond_, condPu, series, 0);

			this->tbxConductometerPu->Text = System::Math::Round(condPu, 3).ToString();
			this->lblShortCond->Text = System::Math::Round(condPu, 0).ToString();
		}
	}

	private: void OnValueRead(uint8_t addr, int parId, String^ data)
	{
		if (this->InvokeRequired)
		{
			this->BeginInvoke(gcnew UpdateValueDelegate(this, &MainForm::OnValueRead), addr, parId, data);
			return;
		}

		if (addr == bua_->ModuleAddress)
		{
			BuaValuesRead(parId, data);
		}
		else if (addr >= light_->LightMinAddress && addr <= light_->LightMaxAddress)
		{
			LightValuesRead(parId, data);
		}
		else if (addr == roots_->ModuleAddress)
		{
			if (parId == VtcRegisters::DebugOutReg1) this->rtbDebugOut->Clear(); // DEBUG: For debug out only...

			RootsValuesRead(parId, data);
		}
		else if (addr == airFilter_->ModuleAddress)
		{
			AirFilterValuesRead(parId, data);
		}
		else if (addr == mkVm_->ModuleAddress)
		{
			MkVmValuesRead(parId, data);
		}
	}

	private: void UpdateMakeWaterButtonState(System::Windows::Forms::Button^ button, System::String^ data)
	{
		int value;

		if (int::TryParse(data, value))
		{
			UpdateButtonState(button, value);

			if (bua_->MakeWaterState != value)
			{
				if (value == 1)
					LogMessage("Запуск алгоритма приготовления раствора");
				else
					LogMessage("Остановка алгоритма приготовления раствора");
			}

			bua_->MakeWaterState = value;
		}
	}

	private: void UpdateFanBlowerState(int num, System::Windows::Forms::Button^ button, System::String^ data)
	{
		int value;

		if (int::TryParse(data, value))
		{
			airFilter_->SetData(num, value);
		}

		UpdateButtonState(button, value);
	}

	private: void UpdateButtonState(System::Windows::Forms::Button^ button, int state)
	{
		state == 1 ? button->BackColor = Color::Lime : button->ResetBackColor();
	}

	private: void UpdateChart(DataVisualization::Charting::Chart^ chart, MyChart* chartData, double y, Series^ series)
	{
		double x = System::DateTime::Now.ToOADate();

		chartData->UpdateChart(series, x, y);
		chartData->ScrollChart(chart);
		chartData->CutChartTail(series, chart, static_cast<int>(chartHistoryValue_));
	}

	private: void UpdateChart(DataVisualization::Charting::Chart^ chart, MyChart* chartData, double y, Series^ series, int seriesNumber)
	{
		double x = System::DateTime::Now.ToOADate();

		chartData->UpdateChart(series, chart, seriesNumber, x, y);
		chartData->ScrollChart(chart);
		chartData->CutChartTail(series, chart, static_cast<int>(chartHistoryValue_));
	}

	private: void UpdateLightState(System::String^ data, int& enabled, System::Windows::Forms::TextBox^ textBox,
		System::Windows::Forms::TrackBar^ trackBar, System::Windows::Forms::Button^ button, int& editFlag)
	{
		textBox->Text = data;
		int value = System::Int32::Parse(data);

		if (enabled != 0)
		{
			int dat = 100 * value / 255;
			//enabled = 0; // FIXIT: ???

			//if (editFlag == light_->EditEnable)
			//{
			//	trackBar->Value = max(dat, 1);
			//	editFlag = light_->EditDisable;
			//}
		}

		if (value > 0)
		{
			enabled = 1;
			button->BackColor = Color::Lime;
		}
		else if (value == 0)
		{
			enabled = 0;
			button->ResetBackColor();
		}
	}

	private: void UpdateFanBlowState(System::String^ value)
	{
		UpdateLightState(value, light_->sFanEnabled, this->tbFanBlowRaw, this->trbFanBlow, this->btnFanEnable, light_->sFanEditFlag);
	}

	private: void UpdateValveBtn(System::String^ value, Actuator* device, const int* number, System::Windows::Forms::Button^ button)
	{
		int val = System::Int32::Parse(value);

		if (device->GetValveState(*number) != val)
		{
			device->SetValveState(*number, val);
			val == 1 ? button->BackColor = Color::Lime : button->ResetBackColor();
		}
	}

	private: void UpdatePumpBtn(System::String^ value, Actuator* device, const int* number, System::Windows::Forms::Button^ button)
	{
		int val = System::Int32::Parse(value);

		if (device->GetPumpState(*number) != val)
		{
			device->SetPumpState(*number, val);
			val == 1 ? button->BackColor = Color::Lime : button->ResetBackColor();
		}
	}

	private: void ScrollToTheEndText()
	{
		if (this->chbLogAutoscroll->Checked)
		{
			if (rtbLog->TextLength > 0)
			{
				rtbLog->SelectionStart = rtbLog->TextLength;
				rtbLog->SelectionLength = 0;
			}
		}
	}

	private: void TrimLogLines(RichTextBox^ richTextBox, int maxLinesBeforeTrim)
	{
		if (Logger::logLength <= maxLinesBeforeTrim)
			return;

		int linesToRemove = System::Math::Max(0, Logger::logLength - maxLinesBeforeTrim / 2);
		int startIndex = richTextBox->GetFirstCharIndexFromLine(linesToRemove);

		if (startIndex < 0)
			startIndex = 0;

		System::String^ currentText = richTextBox->Text;

		if (startIndex > 0)
		{
			try
			{
				System::String^ removedText = currentText->Substring(0, startIndex);

				if (!removedText->EndsWith("\n"))
					removedText += "\r\n";

				System::String^ dirPath = GetFolderPath();
				System::String^ fileName = "vtc_session_" + System::DateTime::Now.ToString("yyyyMMdd") + ".log";
				System::String^ fullPath = System::IO::Path::Combine(dirPath, fileName);

				System::IO::File::AppendAllText(fullPath, removedText, System::Text::Encoding::UTF8);
			}
			catch (System::Exception^ ex)
			{
				System::Diagnostics::Debug::WriteLine("TrimLogLines: не удалось сохранить удаляемый лог: " + ex->Message);
			}
		}

		richTextBox->Text = currentText->Substring(startIndex);
		richTextBox->ClearUndo();
		Logger::logLength = maxLinesBeforeTrim / 2;
	}

	private: void Log(String^ message)
	{
		LogMessage(message);
	}

	private: void LogMessage(String^ message)
	{
		const UINT EM_GETSCROLLPOS = WM_USER + 221; // 0x04DD
		const UINT EM_SETSCROLLPOS = WM_USER + 222; // 0x04DE

		if (rtbLog == nullptr) return;
		if (rtbLog->IsDisposed || rtbLog->Disposing) return;

		if (this->InvokeRequired)
		{
			this->BeginInvoke(gcnew Action<String^>(this, &MainForm::LogMessage), message);
			return;
		}

		bool locked = false;
		Monitor::TryEnter(syncLock_, locked);

		try
		{
			if (String::IsNullOrEmpty(message)) message = String::Empty;

			if (rtbLog->IsDisposed || rtbLog->Disposing) return;

			if (this->chbLogAutoscroll->Checked == false)
			{
				HWND hWnd = reinterpret_cast<HWND>(rtbLog->Handle.ToPointer()); //

				POINT scrollPos = { 0, 0 }; //
				::SendMessage(hWnd, EM_GETSCROLLPOS, static_cast<WPARAM>(0), reinterpret_cast<LPARAM>(&scrollPos));

				int savedSelStart = rtbLog->SelectionStart;
				int savedSelLength = rtbLog->SelectionLength;

				SendMessage(hWnd, WM_SETREDRAW, FALSE, 0);

				rtbLog->AppendText(GetCurrTimeStamp() + " | " + message + Environment::NewLine);

				rtbLog->SelectionStart = savedSelStart;
				rtbLog->SelectionLength = savedSelLength;

				SendMessage(hWnd, EM_SETSCROLLPOS, 0, reinterpret_cast<LPARAM>(&scrollPos));

				SendMessage(hWnd, WM_SETREDRAW, TRUE, 0);
				rtbLog->Invalidate();
			}
			else
			{
				rtbLog->AppendText(GetCurrTimeStamp() + " | " + message + Environment::NewLine);
			}

			Logger::logLength++;

			TrimLogLines(rtbLog, Logger::maxLogLength);
		}
		finally
		{
			if (locked) Monitor::Exit(syncLock_);
		}
	}

	private: void ShowInfo(String^ message)
	{
		const UINT EM_GETSCROLLPOS = WM_USER + 221; // 0x04DD
		const UINT EM_SETSCROLLPOS = WM_USER + 222; // 0x04DE

		if (rtbLog->InvokeRequired)
		{
			rtbLog->BeginInvoke(gcnew Action<String^>(this, &MainForm::LogMessage), message);
			return;
		}

		if (this->IsDisposed || this->Disposing || rtbLog == nullptr) return;

		bool locked = false;
		Monitor::TryEnter(syncLock_, locked);

		try
		{
			if (String::IsNullOrEmpty(message)) message = String::Empty;

			if (this->chbLogAutoscroll->Checked == false)
			{

				HWND hWnd = reinterpret_cast<HWND>(rtbLog->Handle.ToPointer());

				POINT scrollPos = { 0, 0 };
				::SendMessage(hWnd, EM_GETSCROLLPOS, static_cast<WPARAM>(0), reinterpret_cast<LPARAM>(&scrollPos));

				int savedSelStart = rtbLog->SelectionStart;
				int savedSelLength = rtbLog->SelectionLength;

				SendMessage(hWnd, WM_SETREDRAW, FALSE, 0);

				rtbLog->AppendText(message + Environment::NewLine);

				rtbLog->SelectionStart = savedSelStart;
				rtbLog->SelectionLength = savedSelLength;

				SendMessage(hWnd, EM_SETSCROLLPOS, 0, reinterpret_cast<LPARAM>(&scrollPos));

				SendMessage(hWnd, WM_SETREDRAW, TRUE, 0);
				rtbLog->Invalidate();
			}
			else
			{
				rtbLog->AppendText(message + Environment::NewLine);

			}

			Logger::logLength++;
		}
		finally
		{
			if (locked) Monitor::Exit(syncLock_);
		}
	}

	private: static void NativeLogCallback(const char* message, void* context)
	{
		GCHandle handle = GCHandle::FromIntPtr(IntPtr(context));

		if (handle.IsAllocated && handle.Target != nullptr)
		{
			LogHandler^ handler = safe_cast<LogHandler^>(handle.Target);

			if (handler != nullptr)
			{
				String^ msg = gcnew String(message);
				handler(msg);
			}
		}
	}

	private: void SetupLogger()
	{
		logHandlerDelegate_ = gcnew LogHandler(this, &MainForm::LogMessage);
		logHandlerHandle_ = GCHandle::Alloc(logHandlerDelegate_);

		nativeLogCallbackDelegate_ = gcnew NativeLogDelegate(&MainForm::NativeLogCallback);
		nativeLogCallbackHandle_ = GCHandle::Alloc(nativeLogCallbackDelegate_);

		IntPtr funcPtr = Marshal::GetFunctionPointerForDelegate(nativeLogCallbackDelegate_);
		LogCallback nativeCallback = static_cast<LogCallback>(funcPtr.ToPointer());

		IntPtr contextPtr = GCHandle::ToIntPtr(logHandlerHandle_);

		Logger::SetLogger(nativeCallback, contextPtr.ToPointer());

		Logger::logLength = 0;

		syncLock_ = gcnew Object();
	}

	private: System::Void MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
	{
		conveyer_->Abort();
		modbusMgr_->StopPolling();
	}

	private: System::Void MainForm_FormClosed(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e)
	{
		ReleaseFont();
	}

	private: System::Void tcMain_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
	{
		System::Windows::Forms::TabPage^ selectedPage = tcMain->SelectedTab;

		if (selectedPage->Name == L"pageLight")
		{
			if (this->chbDynamicPoll->Checked)
				modbusMgr_->DisablePollingExceptOf(modbusMgr_->ReadLightCmd);
		}
		else if (selectedPage->Name == L"pageBua")
		{
			if (this->chbDynamicPoll->Checked)
				modbusMgr_->DisablePollingExceptOf(modbusMgr_->ReadBuaRegsCmd);
		}
		else if (selectedPage->Name == L"pageRoots")
		{
			if (this->chbDynamicPoll->Checked)
				modbusMgr_->DisablePollingExceptOf(modbusMgr_->ReadRootCmd);
		}
		else if (selectedPage->Name == L"pageLog")
		{
			this->btnSaveLog->Visible = true;
			this->btnClearLog->Visible = true;
			this->chbLogAutoscroll->Visible = true;
			this->rtbLog->Focus();
		}

		if (selectedPage->Name != L"pageLog")
		{
			this->btnSaveLog->Visible = false;
			this->btnClearLog->Visible = false;
			this->chbLogAutoscroll->Visible = false;
		}
	}

	private: boolean IsLightPlateEnabled(int num)
	{
		int min = modbusMgr_->WriteWhiteLight1Cmd;
		int max = modbusMgr_->WriteFanBlow12Cmd;

		int cmd1 = min;
		int cmd2 = modbusMgr_->WriteRedLight1Cmd;
		int cmd3 = modbusMgr_->WriteFanBlow1Cmd;

		int index = 0;

		if (num >= min && num <= max)
		{
			if (num >= cmd3)
			{
				index = num - cmd3;
			}
			else if (num >= cmd2)
			{
				index = num - cmd2;
			}
			else
			{
				index = num - cmd1;
			}

			return chlbLightPlates->GetItemChecked(index);
		}
		else
			return false;
	}

	private: System::Void trbWhiteLight_ValueChanged(System::Object^ sender, System::EventArgs^ e)
	{
		this->tbWhiteLight->Text = this->trbWhiteLight->Value.ToString();
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetWhiteLightCmdNumByIndex(index);

		light_->SetWhiteLightPower(255 * this->trbWhiteLight->Value / 100);

		if (light_->sWhiteEnabled > 0)
		{
			int value = 255 * this->trbWhiteLight->Value / 100;

			if (this->chbLightPlates->Checked)
			{
				for (int i = modbusMgr_->WriteWhiteLight1Cmd; i < modbusMgr_->WriteWhiteLight1Cmd + 12; i++)
				{
					if (IsLightPlateEnabled(i))
						EnableWriteCommand(i, value);
				}
			}
			else
			{
				if (IsLightPlateEnabled(cmdNum))
					EnableWriteCommand(cmdNum, value);
			}
		}
	}

	private: System::Void trbRedLight_ValueChanged(System::Object^ sender, System::EventArgs^ e)
	{
		this->tbRedLight->Text = this->trbRedLight->Value.ToString();
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetRedLightCmdNumByIndex(index);

		light_->SetRedLightPower(255 * this->trbRedLight->Value / 100);

		if (light_->sRedEnabled > 0)
		{
			int value = 255 * this->trbRedLight->Value / 100;

			if (this->chbLightPlates->Checked)
			{
				for (int i = modbusMgr_->WriteRedLight1Cmd; i < modbusMgr_->WriteRedLight1Cmd + 12; i++)
				{
					if (IsLightPlateEnabled(i))
						EnableWriteCommand(i, value);
				}
			}
			else
			{
				if (IsLightPlateEnabled(cmdNum))
					EnableWriteCommand(cmdNum, value);
			}
		}
	}

	private: System::Void trbFanBlow_ValueChanged(System::Object^ sender, System::EventArgs^ e)
	{
		this->tbFanBlow->Text = this->trbFanBlow->Value.ToString();
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetFanBlowCmdNumByIndex(index);

		light_->SetFanPower(255 * this->trbFanBlow->Value / 100);

		if (light_->sFanEnabled > 0)
		{
			int value = 255 * this->trbFanBlow->Value / 100;

			if (this->chbLightPlates->Checked)
			{
				for (int i = modbusMgr_->WriteFanBlow1Cmd; i < modbusMgr_->WriteFanBlow1Cmd + 12; i++)
				{
					if (IsLightPlateEnabled(i))
						EnableWriteCommand(i, value);
				}
			}
			else
			{
				if (IsLightPlateEnabled(cmdNum))
					EnableWriteCommand(cmdNum, value);
			}
		}
	}

	private: System::Void btnWhiteEnable_Click(System::Object^ sender, System::EventArgs^ e)
	{
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetWhiteLightCmdNumByIndex(index);
		int value = 0;

		if (light_->sWhiteEnabled == 0)
		{
			this->tbWhiteLight->Text = this->trbWhiteLight->Value.ToString();
			value = 255 * this->trbWhiteLight->Value / 100;
		}

		if (this->chbLightPlates->Checked)
		{
			for (int i = modbusMgr_->WriteWhiteLight1Cmd; i < modbusMgr_->WriteWhiteLight1Cmd + 12; i++)
			{
				if (IsLightPlateEnabled(i))
					EnableWriteCommand(i, value);
			}
		}
		else
		{
			if (IsLightPlateEnabled(cmdNum))
				EnableWriteCommand(cmdNum, value);
		}
	}

	private: System::Void btnRedEnable_Click(System::Object^ sender, System::EventArgs^ e)
	{
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetRedLightCmdNumByIndex(index);
		int value = 0;

		if (light_->sRedEnabled == 0)
		{
			this->tbRedLight->Text = this->trbRedLight->Value.ToString();
			value = 255 * this->trbRedLight->Value / 100;
		}

		if (this->chbLightPlates->Checked)
		{
			for (int i = modbusMgr_->WriteRedLight1Cmd; i < modbusMgr_->WriteRedLight1Cmd + 12; i++)
			{
				if (IsLightPlateEnabled(i))
					EnableWriteCommand(i, value);
			}
		}
		else
		{
			if (IsLightPlateEnabled(cmdNum))
				EnableWriteCommand(cmdNum, value);
		}
	}

	private: System::Void btnFanEnable_Click(System::Object^ sender, System::EventArgs^ e)
	{
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t cmdNum = GetFanBlowCmdNumByIndex(index);
		int value = 0;

		if (light_->sFanEnabled == 0)
		{
			this->tbFanBlow->Text = this->trbFanBlow->Value.ToString();
			value = 255 * this->trbFanBlow->Value / 100;
		}

		if (this->chbLightPlates->Checked)
		{
			for (int i = modbusMgr_->WriteFanBlow1Cmd; i < modbusMgr_->WriteFanBlow1Cmd + 12; i++)
			{
				if (IsLightPlateEnabled(i))
					EnableWriteCommand(i, value);
			}
		}
		else
		{
			if (IsLightPlateEnabled(cmdNum))
				EnableWriteCommand(cmdNum, value);
		}
	}

	private: System::Void LightPlateKeyUpUpdateValue(System::Windows::Forms::TextBox^ textBox,
		System::Windows::Forms::TrackBar^ trackBar)
	{
		uint16_t value;

		if (uint16_t::TryParse(textBox->Text, value))
		{
			if (value <= 0)
			{
				trackBar->Value = 1;
				return;
			}

			if (value > trackBar->Maximum)
			{
				trackBar->Value = trackBar->Maximum;
				return;
			}

			trackBar->Value = value;
		}
	}

	private: System::Void tbRedLight_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
	{
		LightPlateKeyUpUpdateValue(this->tbRedLight, this->trbRedLight);
	}

	private: System::Void tbWhiteLight_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
	{
		LightPlateKeyUpUpdateValue(this->tbWhiteLight, this->trbWhiteLight);
	}

	private: System::Void tbFanBlow_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
	{
		LightPlateKeyUpUpdateValue(this->tbFanBlow, this->trbFanBlow);
	}

	private: uint8_t GetWhiteLightCmdNumByIndex(int num)
	{
		return num + modbusMgr_->WriteWhiteLight1Cmd;
	}

	private: uint8_t GetRedLightCmdNumByIndex(int num)
	{
		return num + modbusMgr_->WriteRedLight1Cmd;
	}

	private: uint8_t GetFanBlowCmdNumByIndex(int num)
	{
		return num + modbusMgr_->WriteFanBlow1Cmd;
	}

	private: System::Void clbSubsystems_ItemCheck(System::Object^ sender, System::Windows::Forms::ItemCheckEventArgs^ e)
	{
		int const Bua = 0;
		int const Roots = 1;
		int const Light = 2;
		int const AirFilter = 3;
		int const MkVm = 4;
		int const Debug = 5;

		int index = e->Index;

		System::Windows::Forms::CheckState stt = e->CurrentValue;

		bool state = (stt == CheckState::Unchecked);

		switch (index)
		{
		case(Bua):
			modbusMgr_->commands[modbusMgr_->ReadBuaRegsCmd]->Enabled = state;
			break;
		case(Roots):
			modbusMgr_->commands[modbusMgr_->ReadRootCmd]->Enabled = state;
			break;
		case(Light):
			modbusMgr_->commands[modbusMgr_->ReadLightCmd]->Enabled = state;
			break;
		case(AirFilter):
			modbusMgr_->commands[modbusMgr_->ReadAirFilterCmd]->Enabled = state;
			break;
		case(MkVm):
			modbusMgr_->commands[modbusMgr_->ReadMkVmCmd]->Enabled = state;
			break;
		case(Debug):
			modbusMgr_->commands[modbusMgr_->ReadRootDebugCmd]->Enabled = state;
			this->pnlRootsDebugOut->Visible = state;
			break;
		default:
			break;
		}
	}

	private: System::Void timDateTime_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		UpdateDateTime();
		UpdateDateTimeTooltip();

		if (modbusMgr_->IsPollingActive() == false)
			GetAvailablePorts();

		UpdateConveyerStatus();
		UpdateConveyerBuaStatus();
		UpdateConveyerRootsStatus();
		UpdateConveyerLightStatus();
		UpdateTankStatus(1);
		UpdateTankStatus(2);
	}

	private: void UpdateDateTime()
	{
		this->lblTime->Text = System::DateTime::Now.ToString("HH:mm");
		this->lblDate->Text = System::DateTime::Now.ToString("dddd, d MMMM");
	}

	private: void UpdateDateTimeTooltip()
	{
		this->toolTipMain->SetToolTip(this->lblDate, "Сегодня " + System::DateTime::Now.ToString("dddd, d MMMM"));
		this->toolTipMain->SetToolTip(this->lblTime, "Текущее время " + System::DateTime::Now.ToString("HH:mm"));
	}

	private: void UpdateTankStatus(int number)
	{
		System::Windows::Forms::Label^ label;

		number == 1 ? label = this->lblTank1Status : label = this->lblTank2Status;

		switch (bua_->GetTankStatus(number))
		{
		case (bua_->TankStatusFilling): label->Text = "Наполнение"; break;
		case (bua_->TankStatusSprinkle): label->Text = "Полив"; break;
		case (bua_->TankStatusDischarge): label->Text = "Слив"; break;
		default: label->Text = ""; break;
		}
	}

	private: void UpdateConveyerStatus()
	{
		switch (conveyer_->GetStatus())
		{
		case (ConveyerStatus::Disable): this->lblConveyerStatus->Text = "Остановлен"; this->lblConveyerStatus->ResetBackColor(); break;
		case (ConveyerStatus::Enable): this->lblConveyerStatus->Text = "Включен"; this->lblConveyerStatus->BackColor = Color::PaleGreen; break;
		default: break;
		}
	}

	private: void UpdateConveyerBuaStatus()
	{
		switch (conveyer_->GetBuaStatus())
		{
		case (ConveyerStatus::Stop): this->lblConveyerBuaStatus->Text = "Остановка"; this->lblConveyerBuaStatus->BackColor = Color::Khaki; break;
		case (ConveyerStatus::Disable): this->lblConveyerBuaStatus->Text = "Остановлен"; this->lblConveyerBuaStatus->ResetBackColor(); break;
		case (ConveyerStatus::Initializing): this->lblConveyerBuaStatus->Text = "Инициализация"; this->lblConveyerBuaStatus->BackColor = Color::Khaki; break;
		case (ConveyerStatus::BuaStarting): this->lblConveyerBuaStatus->Text = "Запуск"; this->lblConveyerBuaStatus->BackColor = Color::Khaki; break;
		case (ConveyerStatus::BuaWaterEnrichment): this->lblConveyerBuaStatus->Text = "Обогащение воды"; this->lblConveyerBuaStatus->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::BuaFillingTheTank): this->lblConveyerBuaStatus->Text = "Наполнение резервуара"; this->lblConveyerBuaStatus->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::BuaDischarge): this->lblConveyerBuaStatus->Text = "Слив в резервуар"; this->lblConveyerBuaStatus->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::BuaIdle): this->lblConveyerBuaStatus->Text = "Водные резервуары полны"; this->lblConveyerBuaStatus->BackColor = Color::PaleGreen; break;
		default: break;
		}
	}

	private: void UpdateConveyerRootsStatus()
	{
		SetRootLabelStatus(this->lblConveyerRoot1Status, conveyer_->GetRootStatus(1));
		SetRootLabelStatus(this->lblConveyerRoot2Status, conveyer_->GetRootStatus(2));
		SetRootLabelStatus(this->lblConveyerRoot3Status, conveyer_->GetRootStatus(3));
		SetRootLabelStatus(this->lblConveyerRoot4Status, conveyer_->GetRootStatus(4));
		SetRootLabelStatus(this->lblConveyerRoot5Status, conveyer_->GetRootStatus(5));
		SetRootLabelStatus(this->lblConveyerRoot6Status, conveyer_->GetRootStatus(6));
	}

	private: void SetRootLabelStatus(System::Windows::Forms::Label^ label, ConveyerStatus status)
	{
		switch (status)
		{
		case (ConveyerStatus::Stop): label->Text = "Остановка"; label->BackColor = Color::Khaki; break;
		case (ConveyerStatus::Disable): label->Text = "Остановлен"; label->ResetBackColor(); break;
		case (ConveyerStatus::Initializing): label->Text = "Инициализация"; label->BackColor = Color::Khaki; break;
		case (ConveyerStatus::RootsIrrigation): label->Text = "Режим полива"; label->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::RootsStartBubbleRemoving): label->Text = "Запуск режима удаления пузырей"; label->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::RootsBubbleRemoving): label->Text = "Режим удаления пузырей"; label->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::RootsBubbleRemovalDelay): label->Text = "Режим удаления пузырей (пауза)"; label->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::RootsWaitingForPressureDrop): label->Text = "Ожидание понижения давления"; label->BackColor = Color::PaleGreen; break;
		default: break;
		}
	}

	private: void UpdateConveyerLightStatus()
	{
		switch (conveyer_->GetLightStatus())
		{
		case (ConveyerStatus::Stop): this->lblConveyerLightStatus->Text = "Остановка"; this->lblConveyerLightStatus->BackColor = Color::Khaki; break;
		case (ConveyerStatus::Disable): this->lblConveyerLightStatus->Text = "Остановлен"; this->lblConveyerLightStatus->ResetBackColor(); break;
		case (ConveyerStatus::Initializing): this->lblConveyerLightStatus->Text = "Инициализация"; this->lblConveyerLightStatus->BackColor = Color::Khaki; break;
		case (ConveyerStatus::LightBright): this->lblConveyerLightStatus->Text = "Период освещения"; this->lblConveyerLightStatus->BackColor = Color::PaleGreen; break;
		case (ConveyerStatus::LightBlack): this->lblConveyerLightStatus->Text = "Период сна"; this->lblConveyerLightStatus->BackColor = Color::PaleGreen; break;
		default: break;
		}
	}

	private: System::Void chbDynamicPoll_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (!this->chbDynamicPoll->Checked)
		{
			modbusMgr_->EnableAllReadCommands();
		}
	}

	private: System::Void btnRootValve1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve1, modbusMgr_->WriteRootValve1Cmd);
	}

	private: System::Void btnRootValve2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve2, modbusMgr_->WriteRootValve2Cmd);
	}

	private: System::Void btnRootValve3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve3, modbusMgr_->WriteRootValve3Cmd);
	}

	private: System::Void btnRootValve4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve4, modbusMgr_->WriteRootValve4Cmd);
	}

	private: System::Void btnRootValve5_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve5, modbusMgr_->WriteRootValve5Cmd);
	}

	private: System::Void btnRootValve6_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickValve(roots_, roots_->Valve6, modbusMgr_->WriteRootValve6Cmd);
	}

	private: System::Void chbLightPlates_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->chbLightPlates->Checked)
			this->lblCurrLightPlate->Text = this->chbLightPlates->Text;
		else
			this->lblCurrLightPlate->Text = this->chlbLightPlates->Items[this->chlbLightPlates->SelectedIndex]->ToString();
	}

	private: System::Void btnRootPump1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump1, modbusMgr_->WriteRootPump1Cmd);
	}

	private: System::Void btnRootPump2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump2, modbusMgr_->WriteRootPump2Cmd);
	}

	private: System::Void btnRootPump3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump3, modbusMgr_->WriteRootPump3Cmd);
	}

	private: System::Void btnRootPump4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump4, modbusMgr_->WriteRootPump4Cmd);
	}

	private: System::Void btnRootPump5_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump5, modbusMgr_->WriteRootPump5Cmd);
	}

	private: System::Void btnRootPump6_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ClickPump(roots_, roots_->Pump6, modbusMgr_->WriteRootPump6Cmd);
	}

	private: System::Void chlbLightPlates_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
	{
		int index = this->chlbLightPlates->SelectedIndex;
		uint8_t slave = index + 1;

		modbusMgr_->commands[modbusMgr_->ReadLightCmd]->SlaveId = slave;
		light_->sWhiteEditFlag = light_->EditEnable;
		light_->sRedEditFlag = light_->EditEnable;
		light_->sFanEditFlag = light_->EditEnable;

		//light_->SetRedEnabledFlags(index, this->chlbLightPlates->GetItemChecked(index)); // FIXIT: Пока не работает как надо!!!

		if (this->chbLightPlates->Checked == false)
			this->lblCurrLightPlate->Text = "Панель " + slave;
	}

	private: System::Void chbDebugOut_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->chbDebugOut->Checked)
		{
			Logger::debugFlags = Logger::dfDetails;
		}
		else
		{
			Logger::debugFlags = Logger::dfDisable;
		}
	}

	private: System::Void chbN3ImpMode_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->chbN3ImpMode->Checked)
			modbusMgr_->commands[modbusMgr_->WriteBuaPump3Cmd]->RegAddr = VtcRegisters::buaPump3Imp;
		else
			modbusMgr_->commands[modbusMgr_->WriteBuaPump3Cmd]->RegAddr = VtcRegisters::buaPump3Cmd;
	}

	private: System::Void btnClearChart_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ChartClear(this->chartConduct);
		this->chartConduct->ResetAutoValues();
	}

	private: System::Void btnZoomReset_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->FitToData(this->chartConduct);
	}

	private: System::Void btnChartZoomIn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ChartZoomIn(this->chartConduct);
	}

	private: System::Void btnChartZoomOut_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ChartZoomOut(this->chartConduct);
	}

	private: System::Void btnAutoScroll_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (chartCond_->IsAutoScroll)
		{
			this->btnAutoScroll->ResetBackColor();
			chartCond_->IsAutoScroll = false;
		}
		else
		{
			this->btnAutoScroll->BackColor = Color::PaleGreen;
			chartCond_->IsAutoScroll = true;
		}
	}

	private: System::Void btnMixWater_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (bua_->MakeWaterState == 0)
			EnableWriteCommand(modbusMgr_->WriteBuaPipelineCmd, 1);
		else
			EnableWriteCommand(modbusMgr_->WriteBuaPipelineCmd, 0);
	}

	private: System::Void btnThresholdApply_Click(System::Object^ sender, System::EventArgs^ e)
	{
		bua_->SetConductHi((int)this->nudHiThreshold->Value);
		bua_->SetConductLo((int)this->nudLoThreshold->Value);

		EnableWriteCommand(modbusMgr_->WriteBuaLoThresholdCmd, bua_->GetConductLo());
		EnableWriteCommand(modbusMgr_->WriteBuaHiThresholdCmd, bua_->GetConductHi());
		EnableWriteCommand(modbusMgr_->WriteBuaDelayImpCmd, (int)this->nudDelayImpl->Value);
	}

	private: System::Void chartConduct_Customize(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->AdjustAxisToFloat(this->chartConduct->ChartAreas[0]->AxisY, 8);
	}

	private: System::String^ GetFolderPath()
	{
		String^ path = System::IO::Path::Combine(Application::StartupPath, "vtc_data");

		System::IO::Directory::CreateDirectory(path);

		return path;
	}

	private: System::Void SaveChartToCsv()
	{
		String^ fileName = "\\vtc_cond_data_" + System::DateTime::Now.ToString("yyyyMMdd-HHmmss") + ".csv";
		fileName = GetFolderPath() + fileName;

		if (chartCond_->SaveChartToCsv(this->chartConduct, fileName))
			LogMessage("Данные сохранены в файл: " + fileName);
		else
			LogMessage("Ошибка сохранения файла данных (" + GetLastError() + ")");
	}

	private: System::Void btnChartSave_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SaveChartToCsv();
	}

	private: System::Void btnChartScrollUp_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ScrollUp(this->chartConduct);
	}

	private: System::Void btnChartScrollDown_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ScrollDown(this->chartConduct);
	}

	private: System::Void btnChartScrollLeft_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ScrollLeft(this->chartConduct);
	}

	private: System::Void btnChartScrollRight_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartCond_->ScrollRight(this->chartConduct);
	}

	private: System::Void chartPressure1_Customize(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->AdjustAxisToInteger(this->chartPressure->ChartAreas[0]->AxisY);
	}

	private: System::Void btnChartPresAutoScale_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->FitToData(this->chartPressure);
	}

	private: System::Void btnChartPresZoomIn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ChartZoomIn(this->chartPressure);
	}

	private: System::Void btnChartPresZoomOut_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ChartZoomOut(this->chartPressure);
	}

	private: System::Void btnChartPresAutoScroll_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (chartPress_->IsAutoScroll)
		{
			this->btnChartPresAutoScroll->ResetBackColor();
			chartPress_->IsAutoScroll = false;
		}
		else
		{
			this->btnChartPresAutoScroll->BackColor = Color::PaleGreen;
			chartPress_->IsAutoScroll = true;
		}
	}

	private: System::Void btnChartPresScrollUp_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ScrollUp(this->chartPressure);
	}

	private: System::Void btnChartPresScrollDown_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ScrollDown(this->chartPressure);
	}

	private: System::Void btnChartPresScrollLeft_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ScrollLeft(this->chartPressure);
	}

	private: System::Void btnChartPresScrollRight_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ScrollRight(this->chartPressure);
	}

	private: System::Void btnChartPresSave_Click(System::Object^ sender, System::EventArgs^ e)
	{
		String^ fileName = "\\vtc_pres_data_" + System::DateTime::Now.ToString("yyyyMMdd-HHmmss") + ".csv";
		fileName = GetFolderPath() + fileName;

		if (chartPress_->SaveChartToCsv(this->chartPressure, fileName))
			LogMessage("Данные сохранены в файл: " + fileName);
		else
			LogMessage("Ошибка сохранения файла данных (" + GetLastError() + ")");
	}

	private: System::Void btnChartPresClear_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartPress_->ChartClear(this->chartPressure);
		this->chartPressure->ResetAutoValues();
	}

	private: System::Void SetChartButtonState(System::Windows::Forms::Button^ btn, System::Windows::Forms::DataVisualization::Charting::Chart^ chart,
		System::String^ seriesName, System::Drawing::Color color, SetChartOptions^ SetChart, ResetChartOptions^ ResetChart)
	{
		System::Windows::Forms::DataVisualization::Charting::SeriesCollection^ seriesCollection = chart->Series;

		int enCount = 0;

		for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
		{
			if (series->Enabled)
				enCount++;
		}

		if (safe_cast<int>(btn->Tag) == 1)
		{
			if (enCount == seriesCollection->Count)
			{
				for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
				{
					if (series->Name != seriesName)
						chart->Series[series->Name]->Enabled = false;
				}

				ResetChart();
				btn->BackColor = Color::PaleGreen;
				btn->ForeColor = color;
				btn->Tag = 1;
			}
			else if (enCount < 2)
			{
				SetChart();

				for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
				{
					chart->Series[series->Name]->Enabled = true;
				}
			}
			else
			{
				btn->ResetBackColor();
				btn->ForeColor = Color::LightGray;
				btn->Tag = 0;
				chart->Series[seriesName]->Enabled = false;
				chart->Focus();
			}
		}
		else if (safe_cast<int>(btn->Tag) == 0)
		{
			btn->BackColor = Color::PaleGreen;
			btn->ForeColor = color;
			btn->Tag = 1;
			chart->Series[seriesName]->Enabled = true;
		}
	}

	private: System::Void btnChartPres1Select_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartPres1Select, this->chartPressure, "BuaSeriesPress2", Color::LimeGreen,
			gcnew SetChartOptions(this, &MainForm::SetBuaChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetBuaChartBtnParams));
	}

	private: System::Void btnChartPres2Select_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartPres2Select, this->chartPressure, "BuaSeriesPress1", Color::RoyalBlue,
			gcnew SetChartOptions(this, &MainForm::SetBuaChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetBuaChartBtnParams));
	}

	private: System::Void SetFontSize(System::Windows::Forms::Label^ label, float size)
	{
		label->Font = gcnew System::Drawing::Font(label->Font->FontFamily, size, label->Font->Style);
	}

	private: System::Void btnChartRootsAutoScale_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->FitToData(this->chartRootsPress);
	}

	private: System::Void btnChartRootsZoomIn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ChartZoomIn(this->chartRootsPress);
	}

	private: System::Void btnChartRootsZoomOut_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ChartZoomOut(this->chartRootsPress);
	}

	private: System::Void btnChartRootsAutoScroll_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (chartRoots_->IsAutoScroll)
		{
			this->btnChartRootsAutoScroll->ResetBackColor();
			chartRoots_->IsAutoScroll = false;
		}
		else
		{
			this->btnChartRootsAutoScroll->BackColor = Color::PaleGreen;
			chartRoots_->IsAutoScroll = true;
		}
	}

	private: System::Void btnChartRootsSelect1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect1, this->chartRootsPress, "Press1", Color::RoyalBlue,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsSelect2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect2, this->chartRootsPress, "Press2", Color::LimeGreen,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsSelect3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect3, this->chartRootsPress, "Press3", Color::Tomato,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsSelect4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect4, this->chartRootsPress, "Press4", Color::Goldenrod,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsSelect5_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect5, this->chartRootsPress, "Press5", Color::MediumTurquoise,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsSelect6_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartRootsSelect6, this->chartRootsPress, "Press6", Color::DarkOrchid,
			gcnew SetChartOptions(this, &MainForm::SetRootsChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetRootsChartBtnParams));
	}

	private: System::Void btnChartRootsScrollRight_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ScrollRight(this->chartRootsPress);
	}

	private: System::Void btnChartRootsScrollLeft_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ScrollLeft(this->chartRootsPress);
	}

	private: System::Void btnChartRootsScrollDown_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ScrollDown(this->chartRootsPress);
	}

	private: System::Void btnChartRootsScrollUp_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ScrollUp(this->chartRootsPress);
	}

	private: System::Void btnChartRootsSave_Click(System::Object^ sender, System::EventArgs^ e)
	{
		String^ fileName = "\\vtc_roots_data_" + System::DateTime::Now.ToString("yyyyMMdd-HHmmss") + ".csv";
		fileName = GetFolderPath() + fileName;

		if (chartRoots_->SaveChartToCsv(this->chartRootsPress, fileName))
			LogMessage("Данные сохранены в файл: " + fileName);
		else
			LogMessage("Ошибка сохранения файла данных (" + GetLastError() + ")");
	}

	private: System::Void btnChartRootsClear_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->ChartClear(this->chartRootsPress);
		this->chartRootsPress->ResetAutoValues();
	}

	private: System::Void chartRootsPress_Customize(System::Object^ sender, System::EventArgs^ e)
	{
		chartRoots_->AdjustAxisToFloat(this->chartRootsPress->ChartAreas[0]->AxisY, 8);
	}

	private: System::Void MainForm_Resize(System::Object^ sender, System::EventArgs^ e)
	{
		int height = this->ClientSize.Height / 2.5;
		this->chartRootsPress->Height = height;
		this->chartAirFilter->Height = height;
		this->chartConduct->Height = height;
		this->chartPressure->Height = height;

		int delta1 = (this->ClientSize.Height - 720) / 5; // FIXIT: Magical numbers
		int delta = (this->ClientSize.Height - 720) / 3; // FIXIT: Magical numbers

		this->lblDescription->Location = System::Drawing::Point(this->lblDescription->Location.X, 102 + delta1); // FIXIT: Magical numbers
		this->pbxBuaBoard->Location = System::Drawing::Point(this->pbxBuaBoard->Location.X, 250 + delta); // FIXIT: Magical numbers
		this->pbxRootsBoard->Location = System::Drawing::Point(this->pbxRootsBoard->Location.X, 419 + delta); // FIXIT: Magical numbers
		this->pbxConveyerBoard->Location = System::Drawing::Point(this->pbxConveyerBoard->Location.X, 419 + delta); // FIXIT: Magical numbers
		this->pbxSettingsBoard->Location = System::Drawing::Point(this->pbxSettingsBoard->Location.X, 419 + delta); // FIXIT: Magical numbers
		this->pbxLightBoard->Location = System::Drawing::Point(this->pbxLightBoard->Location.X, 250 + delta); // FIXIT: Magical numbers
		this->pnlShortInfo->Location = System::Drawing::Point(this->pnlShortInfo->Location.X, 250 + delta); // FIXIT: Magical numbers
	}

	private: System::Void StartConveyer()
	{
		if (conveyer_->IsConveyerActive() == false)
		{
			if (modbusMgr_->IsPollingActive())
			{
				modbusMgr_->commands[modbusMgr_->WriteBuaPump3Cmd]->RegAddr = VtcRegisters::buaPump3Imp; // INFO: Enable impulse mode
				this->btnStartConveyer->BackColor = Color::PaleGreen;
				this->btnStartConveyer->Text = "Выключить";
				conveyer_->Start();

				EnableConveyerRootsSelection(false);
			}
		}
	}

	private: System::Void StopConveyer()
	{
		if (conveyer_->IsConveyerActive())
		{
			modbusMgr_->commands[modbusMgr_->WriteBuaPump3Cmd]->RegAddr = VtcRegisters::buaPump3Cmd; // INFO: Disable impulse mode
			this->btnStartConveyer->ResetBackColor();
			this->btnStartConveyer->Text = "Включить";
			conveyer_->Stop();

			EnableConveyerRootsSelection(true);
		}
	}

	private: System::Void btnStartConveyer_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (conveyer_->IsConveyerActive() == false)
			StartConveyer();
		else
			StopConveyer();
	}

	private: System::Void cmbConveyerPhotoperiod_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
	{
		float value;

		if (float::TryParse(this->cmbConveyerPhotoperiod->Text, value))
			light_->SetPhotoperiod(value);
	}

	private: System::Void cmbConveyerPhotoperiod_TextUpdate(System::Object^ sender, System::EventArgs^ e)
	{
		cmbConveyerPhotoperiod_SelectedIndexChanged(sender, e);
	}

	private: System::Void nudChartHistory_ValueChanged(System::Object^ sender, System::EventArgs^ e)
	{
		chartHistoryValue_ = this->nudChartHistory->Value;
	}

	private: System::Void btnChartAirFilterAutoScale_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->FitToData(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterZoomIn_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ChartZoomIn(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterZoomOut_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ChartZoomOut(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterAutoScroll_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (chartAirFilter_->IsAutoScroll)
		{
			this->btnChartAirFilterAutoScroll->ResetBackColor();
			chartAirFilter_->IsAutoScroll = false;
		}
		else
		{
			this->btnChartAirFilterAutoScroll->BackColor = Color::PaleGreen;
			chartAirFilter_->IsAutoScroll = true;
		}
	}

	private: System::Void btnChartAirFilterSelect1_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartAirFilterSelect1, this->chartAirFilter, "AirFilterSeries1", Color::Tomato,
			gcnew SetChartOptions(this, &MainForm::SetAirFilterChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetAirFilterChartBtnParams));
	}

	private: System::Void btnChartAirFilterSelect2_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartAirFilterSelect2, this->chartAirFilter, "AirFilterSeries2", Color::DodgerBlue,
			gcnew SetChartOptions(this, &MainForm::SetAirFilterChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetAirFilterChartBtnParams));
	}

	private: System::Void btnChartAirFilterSelect3_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartAirFilterSelect3, this->chartAirFilter, "AirFilterSeries3", Color::Orange,
			gcnew SetChartOptions(this, &MainForm::SetAirFilterChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetAirFilterChartBtnParams));
	}

	private: System::Void btnChartAirFilterSelect4_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SetChartButtonState(this->btnChartAirFilterSelect4, this->chartAirFilter, "AirFilterSeries4", Color::MediumTurquoise,
			gcnew SetChartOptions(this, &MainForm::SetAirFilterChartBtnParams), gcnew ResetChartOptions(this, &MainForm::ResetAirFilterChartBtnParams));
	}

	private: System::Void btnChartAirFilterScrollUp_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ScrollUp(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterScrollDown_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ScrollDown(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterScrollLeft_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ScrollLeft(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterScrollRight_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ScrollRight(this->chartAirFilter);
	}

	private: System::Void btnChartAirFilterSave_Click(System::Object^ sender, System::EventArgs^ e)
	{
		String^ fileName = "\\vtc_airfilter_data_" + System::DateTime::Now.ToString("yyyyMMdd-HHmmss") + ".csv";
		fileName = GetFolderPath() + fileName;

		if (chartAirFilter_->SaveChartToCsv(this->chartAirFilter, fileName))
			LogMessage("Данные сохранены в файл: " + fileName);
		else
			LogMessage("Ошибка сохранения файла (" + GetLastError() + ")");
	}

	private: System::Void btnChartAirFilterClear_Click(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->ChartClear(this->chartAirFilter);
		this->chartAirFilter->ResetAutoValues();
	}

	private: System::Void chartAirFilter_Customize(System::Object^ sender, System::EventArgs^ e)
	{
		chartAirFilter_->AdjustAxisToFloat(this->chartAirFilter->ChartAreas[0]->AxisY, 8);
	}

	private: System::Void btnFanBlowEnable_Click(System::Object^ sender, System::EventArgs^ e)
	{
		EnableWriteCommand(modbusMgr_->WriteAirFilterFanBlowerCmd, airFilter_->GetFanBlowerState() ^ 1);
	}

	private: System::Void btnRootsReset_Click(System::Object^ sender, System::EventArgs^ e)
	{
		EnableWriteCommand(modbusMgr_->WriteRootResetCmd, 1);
	}

	private: System::Void chbRoot1Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(1, this->chbRoot1Enable->Checked);
	}

	private: System::Void chbRoot2Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(2, this->chbRoot2Enable->Checked);
	}

	private: System::Void chbRoot3Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(3, this->chbRoot3Enable->Checked);
	}

	private: System::Void chbRoot4Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(4, this->chbRoot4Enable->Checked);
	}

	private: System::Void chbRoot5Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(5, this->chbRoot5Enable->Checked);
	}

	private: System::Void chbRoot6Enable_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		roots_->SetRootEnable(6, this->chbRoot6Enable->Checked);
	}

	private: System::Void chbLogAutoscroll_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->chbLogAutoscroll->Checked == true)
			this->rtbLog->Focus();
	}

	private: System::Void pbxBuaBoard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxBuaBoard->SizeMode = PictureBoxSizeMode::StretchImage;
		this->pbxBuaBoard->BorderStyle = BorderStyle::FixedSingle;
	}

	private: System::Void pbxBuaBoard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxBuaBoard->SizeMode = PictureBoxSizeMode::CenterImage;
		this->pbxBuaBoard->BorderStyle = BorderStyle::None;
	}

	private: System::Void pbxBuaBoard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->tcMain->SelectedIndex = 2;
	}

	private: System::Void pbxLightBoard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxLightBoard->SizeMode = PictureBoxSizeMode::StretchImage;
		this->pbxLightBoard->BorderStyle = BorderStyle::FixedSingle;
	}

	private: System::Void pbxLightBoard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxLightBoard->SizeMode = PictureBoxSizeMode::CenterImage;
		this->pbxLightBoard->BorderStyle = BorderStyle::None;
	}

	private: System::Void pbxRootsBoard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxRootsBoard->SizeMode = PictureBoxSizeMode::StretchImage;
		this->pbxRootsBoard->BorderStyle = BorderStyle::FixedSingle;
	}

	private: System::Void pbxRootsBoard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxRootsBoard->SizeMode = PictureBoxSizeMode::CenterImage;
		this->pbxRootsBoard->BorderStyle = BorderStyle::None;
	}

	private: System::Void pbxConveyerBoard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxConveyerBoard->SizeMode = PictureBoxSizeMode::StretchImage;
		this->pbxConveyerBoard->BorderStyle = BorderStyle::FixedSingle;
	}

	private: System::Void pbxConveyerBoard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxConveyerBoard->SizeMode = PictureBoxSizeMode::CenterImage;
		this->pbxConveyerBoard->BorderStyle = BorderStyle::None;
	}

	private: System::Void pbxSettingsBoard_MouseEnter(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxSettingsBoard->SizeMode = PictureBoxSizeMode::StretchImage;
		this->pbxSettingsBoard->BorderStyle = BorderStyle::FixedSingle;
	}

	private: System::Void pbxSettingsBoard_MouseLeave(System::Object^ sender, System::EventArgs^ e)
	{
		this->pbxSettingsBoard->SizeMode = PictureBoxSizeMode::CenterImage;
		this->pbxSettingsBoard->BorderStyle = BorderStyle::None;
	}

	private: System::Void pbxLightBoard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->tcMain->SelectedIndex = 1;
	}

	private: System::Void pbxRootsBoard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->tcMain->SelectedIndex = 3;
	}

	private: System::Void pbxConveyerBoard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->tcMain->SelectedIndex = 4;
	}

	private: System::Void pbxSettingsBoard_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->tcMain->SelectedIndex = 6;
	}

	private: void SaveLogFile()
	{
		System::String^ dirPath = GetFolderPath();
		System::String^ fileName = "vtc_session_" + System::DateTime::Now.ToString("yyyyMMdd-HHmmss") + ".log";
		System::String^ fullPath = System::IO::Path::Combine(dirPath, fileName);

		try
		{
			System::IO::File::WriteAllText(fullPath, this->rtbLog->Text, System::Text::Encoding::UTF8);
			LogMessage("Данные журнала успешно сохранены в файл: " + fullPath);
		}
		catch (System::UnauthorizedAccessException^ ex)
		{
			LogMessage("Нет прав на запись в: " + dirPath + " : " + ex->Message);
		}
		catch (System::IO::IOException^ ex)
		{
			LogMessage("Ошибка ввода-вывода: " + ex->Message);
		}
		catch (System::Exception^ ex)
		{
			LogMessage("Не удалось сохранить файл: " + ex->Message);
		}
	}

	private: System::Void btnSaveLog_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SaveLogFile();
	}
	};
}
