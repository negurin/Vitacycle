#include "Chart.h"

MyChart::MyChart(int seriesCount)
{
	isPacked.resize(seriesCount, false);
}

void MyChart::ResetZoomAxisX(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	axis->ScaleView->ZoomReset(0);
}

void MyChart::ResetZoomAxisY(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	axis->ScaleView->ZoomReset(0);
}

void MyChart::ResetZoomChart(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
	System::Windows::Forms::DataVisualization::Charting::Axis^ axisY)
{
	axisX->ScaleView->ZoomReset(0);
	axisY->ScaleView->ZoomReset(0);
}

void MyChart::ResetZoomChart(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	chart->ChartAreas[0]->AxisX->ScaleView->ZoomReset(0);
	chart->ChartAreas[0]->AxisY->ScaleView->ZoomReset(0);
}

void MyChart::AxisZoomIn(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	if (axis == nullptr) return;

	double viewMin = axis->ScaleView->ViewMinimum;
	double viewMax = axis->ScaleView->ViewMaximum;
	double range = viewMax - viewMin;

	if (!(range > 0.0) || System::Double::IsNaN(range) || System::Double::IsInfinity(range))
		return;

	double viewStart = viewMin + (range * ZoomFactor / 100.0);
	double viewEnd = viewMax - (range * ZoomFactor / 100.0);

	if (viewEnd <= viewStart) return;

	if (axis->ScaleView->MinSize > 0 && (viewEnd - viewStart) < axis->ScaleView->MinSize)
		return;

	axis->ScaleView->Zoom(viewStart, viewEnd);
}

void MyChart::AxisZoomOut(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	if (axis == nullptr) return;

	double viewMin = axis->ScaleView->ViewMinimum;
	double viewMax = axis->ScaleView->ViewMaximum;

	double range = viewMax - viewMin;

	if (!(range > 0.0) || System::Double::IsNaN(range) || System::Double::IsInfinity(range))
		return;

	double viewStart = viewMin - (range * ZoomFactor / 100);
	double viewEnd = viewMax + (range * ZoomFactor / 100);

	if (viewEnd <= viewStart) return;

	if (axis->ScaleView->MinSize > 0 && (viewEnd - viewStart) < axis->ScaleView->MinSize)
		return;

	axis->ScaleView->Zoom(viewStart, viewEnd);
}

void MyChart::ChartZoomIn(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
	System::Windows::Forms::DataVisualization::Charting::Axis^ axisY)
{
	AxisZoomIn(axisX);
	AxisZoomIn(axisY);
}

void MyChart::ChartZoomIn(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	AxisZoomIn(chart->ChartAreas[0]->AxisX);
	AxisZoomIn(chart->ChartAreas[0]->AxisY);
}

void MyChart::ChartZoomOut(System::Windows::Forms::DataVisualization::Charting::Axis^ axisX,
	System::Windows::Forms::DataVisualization::Charting::Axis^ axisY)
{
	AxisZoomOut(axisX);
	AxisZoomOut(axisY);
}

void MyChart::ChartZoomOut(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	AxisZoomOut(chart->ChartAreas[0]->AxisX);
	AxisZoomOut(chart->ChartAreas[0]->AxisY);
}

void MyChart::ChartClear(System::Windows::Forms::DataVisualization::Charting::Series^ series)
{
	series->Points->Clear();
}

void MyChart::ChartClear(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	System::Windows::Forms::DataVisualization::Charting::ChartArea^ area = chart->ChartAreas[0];

	area->AxisX->Minimum = Double::NaN;
	area->AxisX->Maximum = Double::NaN;
	area->AxisY->Minimum = Double::NaN;
	area->AxisY->Maximum = Double::NaN;


	for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in chart->Series)
	{
		series->Points->Clear();
	}

	for (int i = 0; i < chart->Series->Count; i++)
		isPacked[i] = false;
}

void MyChart::DrawDemoPlot(System::Windows::Forms::DataVisualization::Charting::Series^ series, int offset)
{
	series->Points->Clear();
	const double XMax = 2.0;

	for (int i = 0; i < 50; i++)
	{
		double x = XMax * i / 49.0;
		double y = System::Math::Sin(x * offset) * 100;

		series->Points->AddXY(x, y);
	}
}

void MyChart::FitToData(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	if (chart == nullptr || chart->ChartAreas->Count == 0)
		return;

	auto area = chart->ChartAreas[0];

	area->AxisX->ScaleView->ZoomReset(0);
	area->AxisY->ScaleView->ZoomReset(0);

	double minX = System::Double::MaxValue, maxX = System::Double::MinValue;
	double minY = System::Double::MaxValue, maxY = System::Double::MinValue;
	bool hasPoints = false;

	for each (auto series in chart->Series)
	{
		if (!series->Enabled) continue;
		for each (auto point in series->Points)
		{
			if (point->IsEmpty) continue;

			double x = point->XValue;
			if (System::Double::IsNaN(x) || System::Double::IsInfinity(x)) continue;

			if (point->YValues == nullptr || point->YValues->Length == 0) continue;
			double y = point->YValues[0];
			if (System::Double::IsNaN(y) || System::Double::IsInfinity(y)) continue;

			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
			hasPoints = true;
		}
	}
	if (!hasPoints) return;

	// ---------- X ----------
	// X = DateTime.ToOADate(), единица = сутки.
	// Все зазоры выражаем в долях суток, никаких «натуральных» минимумов!
	const double ONE_SECOND = 1.0 / 86400.0;
	const double ONE_MINUTE = 1.0 / 1440.0;

	double rangeX = maxX - minX;
	if (System::Double::IsNaN(rangeX) || System::Double::IsInfinity(rangeX)) return;

	double marginX;
	if (rangeX < 1e-9)
	{
		// Одна точка (или несколько в один момент времени):
		// окно ~2 минуты вокруг неё.
		marginX = ONE_MINUTE;
	}
	else
	{
		// 5% от диапазона, но не меньше одной секунды —
		// иначе для очень плотных данных ось вырождается.
		marginX = System::Math::Max(rangeX * 0.05, ONE_SECOND);
	}

	double newMinX = minX - marginX;
	double newMaxX = maxX + marginX;

	if (System::Double::IsNaN(newMinX) || System::Double::IsInfinity(newMinX) ||
		System::Double::IsNaN(newMaxX) || System::Double::IsInfinity(newMaxX) ||
		newMinX >= newMaxX)
		return;

	// ---------- Y ----------
	double rangeY = maxY - minY;
	if (System::Double::IsNaN(rangeY) || System::Double::IsInfinity(rangeY)) return;

	double marginY;
	if (rangeY < 1e-9)
	{
		// Одна точка. 10% от |значения| — работает и для 25, и для 100 000.
		marginY = System::Math::Max(System::Math::Abs(minY) * 0.1, 1.0);
	}
	else
	{
		marginY = System::Math::Max(rangeY * 0.2, 0.2);
	}

	double newMinY = minY - marginY;
	double newMaxY = maxY + marginY;

	if (System::Double::IsNaN(newMinY) || System::Double::IsInfinity(newMinY) ||
		System::Double::IsNaN(newMaxY) || System::Double::IsInfinity(newMaxY) ||
		newMinY >= newMaxY)
		return;

	// ---------- Применяем ----------
	area->AxisX->IsStartedFromZero = false;
	area->AxisY->IsStartedFromZero = false;
	area->AxisX->Minimum = newMinX;
	area->AxisX->Maximum = newMaxX;
	area->AxisY->Minimum = newMinY;
	area->AxisY->Maximum = newMaxY;

	chart->Invalidate();
}

void MyChart::ActivateScaleView(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	if (!axis->ScaleView->IsZoomed)
	{
		double range = axis->Maximum - axis->Minimum;

		if (range > 0)
		{
			double newSize = range * 0.99;

			if (newSize < 1.0)
				newSize = range;

			axis->ScaleView->Size = newSize;
			axis->ScaleView->Position = axis->Minimum;
		}
	}
}

void MyChart::AdjustAxisToInteger(System::Windows::Forms::DataVisualization::Charting::Axis^ axis)
{
	double minVis;
	double maxVis;

	if (axis->ScaleView->IsZoomed)
	{
		minVis = axis->ScaleView->ViewMinimum;
		maxVis = axis->ScaleView->ViewMaximum;
	}
	else
	{
		minVis = axis->Minimum;
		maxVis = axis->Maximum;
	}

	double range = maxVis - minVis;

	if (range <= 0.0)
	{
		axis->Interval = 1;
		return;
	}

	int targetTickCount = 8;
	double roughInterval = range / targetTickCount;
	int interval = (int)System::Math::Max(1.0, System::Math::Floor(roughInterval));

	axis->Interval = interval;
	axis->LabelStyle->Format = "F0";
}

void MyChart::AdjustAxisToFloat(System::Windows::Forms::DataVisualization::Charting::Axis^ axis, int targetTickCount /* = 8 */)
{
	if (axis == nullptr) return;

	double minVis, maxVis;

	if (axis->ScaleView->IsZoomed)
	{
		minVis = axis->ScaleView->ViewMinimum;
		maxVis = axis->ScaleView->ViewMaximum;
	}
	else
	{
		minVis = axis->Minimum;
		maxVis = axis->Maximum;
	}

	// Автодиапазон (NaN) или Inf — оставляем расчёт Chart, только задаём формат
	if (System::Double::IsNaN(minVis) || System::Double::IsNaN(maxVis) ||
		System::Double::IsInfinity(minVis) || System::Double::IsInfinity(maxVis))
	{
		axis->LabelStyle->Format = "0.###";
		return;
	}

	// range всегда > 0, независимо от знаков minVis/maxVis
	double range = maxVis - minVis;

	if (!(range > 0.0) || System::Double::IsNaN(range))
	{
		axis->Interval = 1.0;
		axis->LabelStyle->Format = "0.###";
		return;
	}

	// 1. Черновой шаг — положительный, знаки данных тут не участвуют
	double rough = range / System::Math::Max(1, targetTickCount);

	// 2. Округляем к «красивому» 1/2/5 × 10^n.
	//    rough > 0 → Log10/Pow работают корректно для любого диапазона,
	//    включая случаи [-1000, -999.5], [-0.5, 0.5], [100, 200] и т.д.
	double mag = System::Math::Pow(10.0, System::Math::Floor(System::Math::Log10(rough)));
	double norm = rough / mag;      // всегда в [1, 10)
	double nice;

	if (norm < 1.5) nice = 1.0;
	else if (norm < 3.0) nice = 2.0;
	else if (norm < 7.0) nice = 5.0;
	else nice = 10.0;

	double interval = nice * mag;

	// 3. Требование: не более 3 знаков после запятой.
	//    Значит шаг не мельче 0.001 — иначе метки сливаются в «0.000».
	const double minInterval = 0.001;

	if (interval < minInterval) interval = minInterval;
	if (interval <= 0.0 || System::Double::IsNaN(interval)) interval = 1.0;

	axis->Interval = interval;

	// 4. Формат подписей — по величине шага.
	//    Знак минуса .NET добавляет сам, отрицательные значения отображаются корректно.
	int decimals;

	if (interval >= 1.0)  decimals = 0;
	else if (interval >= 0.1)  decimals = 1;
	else if (interval >= 0.01) decimals = 2;
	else decimals = 3;

	switch (decimals)
	{
	case 0:  axis->LabelStyle->Format = "0";     break;
	case 1:  axis->LabelStyle->Format = "0.0";   break;
	case 2:  axis->LabelStyle->Format = "0.00";  break;
	default: axis->LabelStyle->Format = "0.000"; break;
	}
}

void MyChart::UpdateChart(System::Windows::Forms::DataVisualization::Charting::Series^ series, double x, double y)
{
	if (System::Double::IsNaN(x) || System::Double::IsInfinity(x) ||
		System::Double::IsNaN(y) || System::Double::IsInfinity(y))
	{
		return;
	}

	series->Points->AddXY(x, y);
}

void MyChart::UpdateChart(System::Windows::Forms::DataVisualization::Charting::Series^ series,
	System::Windows::Forms::DataVisualization::Charting::Chart^ chart, int seriesNumber, double x, double y)
{
	if (System::Double::IsNaN(x) || System::Double::IsInfinity(x) ||
		System::Double::IsNaN(y) || System::Double::IsInfinity(y))
	{
		return;
	}

	System::Windows::Forms::DataVisualization::Charting::DataPointCollection^ pts = series->Points;
	int pointCount = pts->Count;

	double offset = chart->ChartAreas[0]->AxisX->ScaleView->IsZoomed ? 0.0 : 1.0E-6 * (pointCount * 0.2);

	if (pointCount > 0)
	{
		System::Windows::Forms::DataVisualization::Charting::DataPoint^ last = pts[pointCount - 1];
		double lastY = last->YValues[0];

		if (isPacked[seriesNumber])
		{
			if (lastY == y)
			{
				last->XValue = x;
				//chart->ChartAreas[0]->AxisX->Minimum = x;
				chart->ChartAreas[0]->AxisX->Maximum = x + offset;
				chart->Invalidate();
				//chart->Update();
				return;
			}
			else
			{
				isPacked[seriesNumber] = false;
			}
		}

		isPacked[seriesNumber] = (lastY == y);
	}
	else
	{
		chart->ChartAreas[0]->AxisX->Minimum = x - offset;
	}

	pts->AddXY(x, y);
	chart->ChartAreas[0]->AxisX->Maximum = x + offset;
	chart->Invalidate();
	//series->Points->AddXY(x, y);
}

void MyChart::CutChartTail(System::Windows::Forms::DataVisualization::Charting::Series^ series, int history)
{
	int pointCount = series->Points->Count;
	int chartHistory = System::Math::Max(MinChartHistory, history);
	int tailSize = pointCount / 2;

	if (pointCount < chartHistory) return;

	array<System::Windows::Forms::DataVisualization::Charting::DataPoint^>^ tail = gcnew array<System::Windows::Forms::DataVisualization::Charting::DataPoint^>(tailSize);

	for (int i = 0; i < tailSize; i++)
		tail[i] = series->Points[i + tailSize]->Clone();

	try
	{
		series->Points->SuspendUpdates();

		series->Points->Clear();

		for each (System::Windows::Forms::DataVisualization::Charting::DataPoint ^ point in tail)
			series->Points->Add(point);
	}
	finally
	{
		series->Points->ResumeUpdates();
	}
}

void MyChart::CutChartTail(System::Windows::Forms::DataVisualization::Charting::Series^ series,
	System::Windows::Forms::DataVisualization::Charting::Chart^ chart, int history)
{
	int pointCount = series->Points->Count;
	int chartHistory = System::Math::Max(MinChartHistory, history);
	int tailSize = pointCount / 2;

	if (pointCount < chartHistory) return;

	array<System::Windows::Forms::DataVisualization::Charting::DataPoint^>^ tail = gcnew array<System::Windows::Forms::DataVisualization::Charting::DataPoint^>(tailSize);

	for (int i = 0; i < tailSize; i++)
		tail[i] = series->Points[i + tailSize]->Clone();

	/// Autosave data into file
	SaveChartToCsv(chart);
	///

	try
	{
		series->Points->SuspendUpdates();

		series->Points->Clear();

		for each (System::Windows::Forms::DataVisualization::Charting::DataPoint ^ point in tail)
			series->Points->Add(point);
	}
	finally
	{
		series->Points->ResumeUpdates();
	}
}

bool MyChart::SaveChartToCsv(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	String^ path = System::IO::Path::Combine(System::Windows::Forms::Application::StartupPath, "vtc_data_autosave");
	System::IO::Directory::CreateDirectory(path);

	String^ chartName = chart->Name;
	String^ fileName = "\\vtc_data_" + chartName + "_" + System::DateTime::Now.ToString("yyyyMMdd—HHmmss") + ".csv";

	return SaveChartToCsv(chart, path + fileName);
}

bool MyChart::SaveChartToCsv(System::Windows::Forms::DataVisualization::Charting::Chart^ chart, System::String^ fileName)
{
	bool result = false;
	System::IO::StreamWriter^ writer = nullptr;

	try
	{
		writer = gcnew System::IO::StreamWriter(fileName, false, System::Text::Encoding::UTF8);
		System::Globalization::CultureInfo^ culture = System::Globalization::CultureInfo::InvariantCulture;

		System::Windows::Forms::DataVisualization::Charting::SeriesCollection^ seriesCollection = chart->Series;

		if (seriesCollection->Count == 0)
		{
			writer->Close();
			return false;
		}

		// 1. Уникальные X по всем сериям, сразу отсортированные по возрастанию
		System::Collections::Generic::SortedSet<double>^ allX =
			gcnew System::Collections::Generic::SortedSet<double>();

		for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
		{
			for each (System::Windows::Forms::DataVisualization::Charting::DataPoint ^ point in series->Points)
			{
				allX->Add(point->XValue);
			}
		}

		// 2. Заголовок
		System::Text::StringBuilder^ header = gcnew System::Text::StringBuilder();
		header->Append("Time");

		for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
		{
			header->Append(";");
			header->Append(series->LegendText);
		}
		writer->WriteLine(header->ToString());

		// 3. Для каждой серии — словарь X -> Y (реальные точки, без подстановок)
		System::Collections::Generic::List<System::Collections::Generic::Dictionary<double, double>^>^ seriesDicts =
			gcnew System::Collections::Generic::List<System::Collections::Generic::Dictionary<double, double>^>();

		for each (System::Windows::Forms::DataVisualization::Charting::Series ^ series in seriesCollection)
		{
			System::Collections::Generic::Dictionary<double, double>^ dict =
				gcnew System::Collections::Generic::Dictionary<double, double>();

			for each (System::Windows::Forms::DataVisualization::Charting::DataPoint ^ point in series->Points)
			{
				// Если X в серии повторяется — останется последнее значение.
				// Если такое поведение нежелательно, обработайте дубликаты отдельно.
				dict[point->XValue] = point->YValues[0];
			}

			seriesDicts->Add(dict);
		}

		// 4. Строки в хронологическом порядке; отсутствующие точки — пустая ячейка
		for each (double x in allX)
		{
			System::Text::StringBuilder^ line = gcnew System::Text::StringBuilder();

			System::DateTime dt = System::DateTime::FromOADate(x);
			line->Append(dt.ToString("yyyy-MM-dd HH:mm:ss.fff", culture));

			for (int i = 0; i < seriesCollection->Count; i++)
			{
				line->Append(";");

				System::Collections::Generic::Dictionary<double, double>^ currentDict = seriesDicts[i];

				if (currentDict->ContainsKey(x))
				{
					// Реальная точка — пишем значение
					line->Append(currentDict[x].ToString(culture));
				}
				// else: ячейка остаётся пустой — на графике в этой серии точки нет
			}

			writer->WriteLine(line->ToString());
		}

		writer->Close();
		writer = nullptr;
		result = true;
	}
	catch (...)
	{
		if (writer != nullptr)
		{
			try { writer->Close(); }
			catch (...) {}
		}
	}

	return result;
}

void MyChart::ScrollChart(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	if (IsAutoScroll)
		chart->ChartAreas[0]->AxisX->ScaleView->Scroll(System::Windows::Forms::DataVisualization::Charting::ScrollType::Last);
}

void MyChart::ScrollRight(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	double viewSize = chart->ChartAreas[0]->AxisX->ScaleView->ViewMaximum - chart->ChartAreas[0]->AxisX->ScaleView->ViewMinimum;
	viewSize = viewSize / 4;
	double step = (viewSize > 0) ? viewSize * ScrollStepFactor : 0.5;
	double newPos = chart->ChartAreas[0]->AxisX->ScaleView->Position + viewSize;

	chart->ChartAreas[0]->AxisX->ScaleView->Scroll(newPos);
}

void MyChart::ScrollLeft(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	double viewSize = chart->ChartAreas[0]->AxisX->ScaleView->ViewMaximum - chart->ChartAreas[0]->AxisX->ScaleView->ViewMinimum;
	viewSize = viewSize / 4;
	double step = (viewSize > 0) ? viewSize * ScrollStepFactor : 0.5;
	double newPos = chart->ChartAreas[0]->AxisX->ScaleView->Position - viewSize;

	chart->ChartAreas[0]->AxisX->ScaleView->Scroll(newPos);
}

void MyChart::ScrollUp(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	double viewSize = chart->ChartAreas[0]->AxisY->ScaleView->ViewMaximum - chart->ChartAreas[0]->AxisY->ScaleView->ViewMinimum;
	viewSize = viewSize / 4;
	double step = (viewSize > 0) ? viewSize * ScrollStepFactor : 1.0;
	double newPos = chart->ChartAreas[0]->AxisY->ScaleView->Position + viewSize;

	chart->ChartAreas[0]->AxisY->ScaleView->Scroll(newPos);
}

void MyChart::ScrollDown(System::Windows::Forms::DataVisualization::Charting::Chart^ chart)
{
	double viewSize = chart->ChartAreas[0]->AxisY->ScaleView->ViewMaximum - chart->ChartAreas[0]->AxisY->ScaleView->ViewMinimum;
	viewSize = viewSize / 4;
	double step = (viewSize > 0) ? viewSize * ScrollStepFactor : 1.0;
	double newPos = chart->ChartAreas[0]->AxisY->ScaleView->Position - viewSize;

	chart->ChartAreas[0]->AxisY->ScaleView->Scroll(newPos);
}
