@set BASE=..\prj\MSVC
@set TCPlugin=%BASE%\TCPlugin

@set ARPackExe=%BASE%\ArithmeticConsole\x64\Release\ARPack.exe
@set Plugin.wcx64=%TCPlugin%\x64\Release\arpacker.wcx64
@set Pluginst=%TCPlugin%\install\pluginst.inf
@set License=%TCPlugin%\ARPacker.license.txt
@set Readme=%TCPlugin%\ARPacker.Readme.txt

"c:\Program Files\WinRAR\winrar.exe" a -afzip -ep ARPackerPlugin %Plugin.wcx64% %Pluginst% %License% %Readme%

"c:\Program Files\WinRAR\winrar.exe" a -afzip -ep ARPacker ARPackerPlugin.zip %ARPackExe%
 


