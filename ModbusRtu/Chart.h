#pragma once
#include <vector>

using namespace System;
using namespace System::Collections::Generic;

class MyChart
{
public:
	MyChart(int seriesCount = 1);

	void ResetZoomAxisX(System::Windows::Forms::DataVisualization::Charting::Axis^ axis);
	void ResetZoomAxisY(System::Windows::Forms::DataVisualization::Charting::Axis^ axis);

	void ResetZoomChart(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
		System::Windows::Forms::DataVisualization::Charting::Axis^ axisY);

	void ResetZoomChart(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);

	void AxisZoomIn(System::Windows::Forms::DataVisualization::Charting::Axis^ axis);
	void AxisZoomOut(System::Windows::Forms::DataVisualization::Charting::Axis^ axis);

	void ChartZoomIn(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
		System::Windows::Forms::DataVisualization::Charting::Axis^ axisY);

	void ChartZoomOut(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
		System::Windows::Forms::DataVisualization::Charting::Axis^ axisY);

	void ChartZoomIn(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void ChartZoomOut(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);

	void ChartClear(System::Windows::Forms::DataVisualization::Charting::Series^ series);
	void ChartClear(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);

	void DrawDemoPlot(System::Windows::Forms::DataVisualization::Charting::Series^ series, int offset = 2);

	void FitToData(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void AdjustAxisToInteger(System::Windows::Forms::DataVisualization::Charting::Axis^ axis);
	void AdjustAxisToFloat(System::Windows::Forms::DataVisualization::Charting::Axis^ axis, int targetTickCount);

	void UpdateChart(System::Windows::Forms::DataVisualization::Charting::Series^ series, double x, double y);
	void UpdateChart(System::Windows::Forms::DataVisualization::Charting::Series^ series,
		System::Windows::Forms::DataVisualization::Charting::Chart^ chart, int seriesNumber, double x, double y);
	void CutChartTail(System::Windows::Forms::DataVisualization::Charting::Series^ series, int history);
	void CutChartTail(System::Windows::Forms::DataVisualization::Charting::Series^ series,
		System::Windows::Forms::DataVisualization::Charting::Chart^ chart, int history);

	void ScrollChart(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);

	bool SaveChartToCsv(System::Windows::Forms::DataVisualization::Charting::Chart^ chart, System::String^ fileName);
	bool SaveChartToCsv(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void ScrollRight(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void ScrollLeft(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void ScrollUp(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);
	void ScrollDown(System::Windows::Forms::DataVisualization::Charting::Chart^ chart);

	void ActivateScaleView(System::Windows::Forms::DataVisualization::Charting::Axis^ axis); // FIXIT: not used!

private:
	const int ZoomFactor = 25; // Percent
	const double ScrollStepFactor = 0.001;
	//bool isPacked = false;
	std::vector<bool> isPacked;

public:
	static const int MinChartHistory = 100;
	bool IsAutoScroll = true;
};

