

rem need 7zip to be installed and added to path to work 

rmdir GAME /s /q
mkdir GAME

rem build sprite atlas for zip 
rem xglue spr3
REM XGLUE7 [spritedir] [border px] [ optimise? 1:0] [bleed 0-16]
xglue7 spr3 8 1 0

move spr3.png  data/spr3.png  
move spr3.xms  data/spr3.xms 
del spr3.js 

xglue7 spr8 8 1 0

move spr8.png  data/spr8.png  
move spr8.xms  data/spr8.xms 
del spr8.js 

rem need to be save az .zip to use that compression
7z a -y GAME\data.zip data
ren GAME\data.zip data.dat

copy OpenAL32.dll GAME\OpenAL32.dll
copy help.txt GAME\help.txt
copy credits.txt GAME\credits.txt
copy patch.txt GAME\patch.txt

call "C:\Program Files (x86)\Microsoft Visual Studio 8\VC\vcvarsall.bat" x86
msbuild /p:Configuration=Release 
rem msbuild /p:Configuration=Release /t:Rebuild /p:Platform="x86"

copy Release\w64.exe GAME\NekkroBox.exe

PAUSE
