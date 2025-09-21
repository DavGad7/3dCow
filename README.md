3dCow


הוראות בנייה

התקן CMake (https://cmake.org/download/
)

התקן OpenGL, GLFW ו־GLAD (מומלץ דרך vcpkg או מנהל החבילות שלך)

הרץ את CMake ליצירת קובצי בנייה:

cmake -S . -B build
cmake --build build

בשביל הרצה בטמינל תרשום
.\build\Release\CartoonCow.exe

צריך להוריד 
OpenGL

GLFW

GLAD (אופציונלי, ל־OpenGL מודרני)

הפעלה נוחה (Windows PowerShell)
--------------------------------
יצרתי סקריפט `run.ps1` בספריית הפרויקט שמבצע configure/build (אם צריך) ואז מריץ 

	.\run.ps1

ניתן לציין קונפיגורציה (Debug/Release):

	.\run.ps1 -Config Debug
אם משהו לא מסתדר אשמח לשלוח לך את הקובץ עם vcpkg שהורד כבר תודה רבה 