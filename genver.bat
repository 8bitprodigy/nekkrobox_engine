hg identify --num >vnum.txt
set /p VN=< vnum.txt 
echo #define PROGVER %VN% >ver.h 
echo char progVer[]=^"%VN%^";  >> ver.h 
del vnum.txt
