#include "MainForm.h"
#include <Windows.h>

using namespace ModbusRtu;

int WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(true);
	MainForm^ form = gcnew MainForm();
	Application::Run(form);
	return 0;
}
