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
יצרתי סקריפט `run.ps1` בספריית הפרויקט שמבצע configure/build (אם צריך) ואז מריץ 

	.\run.ps1

ניתן לציין קונפיגורציה (Debug/Release):

	.\run.ps1 -Config Debug
אם משהו לא מסתדר אשמח לשלוח לך את הקובץ עם vcpkg שהורד כבר תודה רבה 

## GitHub and Build Instructions

If you plan to publish this project to GitHub, it's recommended NOT to include the full `vcpkg` installed tree because it can be large.

Recommended workflow (keep repository small):

1. Remove `vcpkg`/`vcpkg_installed` from the repo (if present). Add them to `.gitignore` (already done).
2. Document dependency steps (below). The recipient runs these commands locally to restore dependencies.

Restore dependencies using vcpkg (example):

```powershell
# clone vcpkg (one-time)
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# install required packages
.\vcpkg install freeglut:x64-windows
# add other packages if needed, e.g. glfw3, glad
```

Configure and build with CMake:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build --config Release
```

Run the program:

```powershell
.\build\Release\CartoonCow.exe
```

Pushing to GitHub (example using command-line):

```powershell
# create remote repository on GitHub (you can use the website or 'gh repo create')
git remote add origin https://github.com/<youruser>/<yourrepo>.git
git branch -M main
git push -u origin main
```

If you want, I can create the remote and push for you if you provide the repo URL or if you have `gh` installed I can run `gh repo create` locally.