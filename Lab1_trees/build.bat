@echo off
rem Сборка ЛР-1. Запуск из папки Lab1_trees:
rem   build            - собрать тесты и сразу запустить
rem   build tests      - то же самое
rem   build cli        - собрать консольное меню и запустить
rem   build bench      - собрать замеры (-O2), запустить и построить графики
rem   build bench 10000000  - замеры до 10^7 элементов (по умолчанию до 10^6)
chcp 65001 >nul

set FLAGS=-std=c++14 -Wall -Wextra -Isrc -Idata -static-libgcc -static-libstdc++
rem Обычное дерево на упорядоченном входе вырождается в цепочку, и рекурсия
rem идёт на глубину n. Стек по умолчанию в Windows (1 МБ) для этого мал — даём 256 МБ.
set STACK=-Wl,--stack,268435456
set TARGET=%1
if "%TARGET%"=="" set TARGET=tests

if not exist build mkdir build

if "%TARGET%"=="tests" (
    g++ %FLAGS% -g tests/main.cpp -o build/tests.exe || goto fail
    build\tests.exe
    goto end
)
if "%TARGET%"=="cli" (
    g++ %FLAGS% %STACK% -g cli/main.cpp -o build/cli.exe || goto fail
    build\cli.exe
    goto end
)
if "%TARGET%"=="bench" (
    g++ %FLAGS% %STACK% -O2 -Ibench bench/bench.cpp -o build/bench.exe || goto fail
    cd build
    bench.exe %2 || (cd .. & goto fail)
    cd ..
    python bench/plot_results.py build/results.csv || echo *** графики не построены: нужен Python и matplotlib (pip install matplotlib) ***
    goto end
)
echo Неизвестная цель: %TARGET%  (tests / cli / bench)
goto end

:fail
echo.
echo *** Ошибка, смотри сообщения выше ***
:end
