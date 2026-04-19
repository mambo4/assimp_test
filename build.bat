set ROOT=%CD%
::cl.exe /Zi /EHsc /nologo /IC:\Users\logan.bender\Documents\my_c\gl\src /FeC:\Users\logan.bender\Documents\my_c\gl\bin\app.exe /FdC:\Users\logan.bender\Documents\my_c\gl\build\ /FoC:\Users\logan.bender\Documents\my_c\gl\build\ src\\*.cpp src\\*.c src\\Clip.cpp user32.lib Gdi32.lib
mkDir bin
mkDir build

cl.exe /Zi /EHsc /nologo /I%root%\src /Fe%root%\bin\app.exe /Fd%root%\build\ /Fo%root%\build\ src\\*.cpp src\\*.c src\\Clip.cpp user32.lib Gdi32.lib
