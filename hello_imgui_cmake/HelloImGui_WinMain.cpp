#include <windows.h>
#include <stdlib.h>  // __argc, __argv: the command line, parsed by the C runtime
#include <exception>
#include <string>


int main(int, char **);


// An app without console (HELLOIMGUI_WIN32_NO_CONSOLE) shows nothing when an exception escapes main():
// show its message in a message box, then exit with an error code.
// (WinMain does not rethrow: MSVC assumes it cannot throw, warning C4297.)
static void ShowExceptionMessageBox(const char* message)
{
  // The message is UTF-8 (e.g. a path), MessageBoxW wants UTF-16
  int length = MultiByteToWideChar(CP_UTF8, 0, message, -1, nullptr, 0);
  std::wstring wideMessage(length, L'\0');
  MultiByteToWideChar(CP_UTF8, 0, message, -1, wideMessage.data(), length);
  MessageBoxW(nullptr, wideMessage.c_str(), L"Unhandled exception", MB_OK | MB_ICONERROR);
}


INT WINAPI WinMain(HINSTANCE /*hInstance*/, HINSTANCE /*hPrevInstance*/, PSTR /*lpCmdLine*/, INT /*nCmdShow*/)
{
  try
  {
    return main(__argc, __argv);
  }
  catch (const std::exception& e)
  {
    ShowExceptionMessageBox(e.what());
    return EXIT_FAILURE;
  }
}
