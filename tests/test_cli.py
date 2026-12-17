from pathlib import Path
import subprocess, sys, tempfile

ROOT = Path(__file__).resolve().parents[1]
EXE = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / "build/lab2.exe"
checks = 0

def run(lines):
    result = subprocess.run([str(EXE)], input="\n".join(lines) + "\n", text=True,
                            encoding="utf-8", capture_output=True, timeout=8, cwd=ROOT)
    assert result.returncode == 0, result.stderr
    return result.stdout

def check(value):
    global checks
    assert value
    checks += 1

# Insert at the beginning, in the middle and at the end; resize the dynamic array.
out = run(["1", "1", "Москва", "30", "10:00",
           "1", "2", "Нижний Новгород", "10", "09:00",
           "1", "2", "Санкт-Петербург", "20", "12:30", "2", "4", "2", "0"])
last = out.rsplit("=== Все поезда ===", 1)[1]
check(last.index("Номер поезда: 10") < last.index("Номер поезда: 20") < last.index("Номер поезда: 30"))
check("Пункт назначения: Нижний Новгород" in out)
check("Позиция 3" in last)
# Edit each field, find by the actual train number, delete by position.
out = run(["1", "1", "Москва", "12", "08:00",
           "6", "1", "1", "Нижний Новгород", "6", "1", "2", "99",
           "6", "1", "3", "23:59", "3", "99", "5", "1", "2", "0"])
check("Найденный поезд:\nПункт назначения: Нижний Новгород\nНомер поезда: 99\nВремя отправления: 23:59" in out)
check("Список поездов пуст." in out)
out = run(["abc", "999", "5", "3", "1", "8", "2", "0"])
check("Требуется целое число" in out)
check("Нет такого пункта меню" in out)
check("Список поездов пуст" in out)
check("Некорректная позиция добавления" in out)
out = run(["1", "1", "Москва", "12", "08:00", "6", "1", "3", "99:99", "2", "3", "404", "0"])
check("Время отправления: 08:00" in out)
check("Не найдено: Поезд №404" in out)
with tempfile.TemporaryDirectory() as folder:
    path = Path(folder) / "текст с пробелами.txt"
    path.write_text("Поезд прибыл вовремя. Ты готов? Сегодня солнечная погода!", encoding="utf-8-sig")
    out = run(["7", str(path), "3", "0"])
    check("Поезд прибыл вовремя." in out and "Сегодня солнечная погода!" in out)
    check("Ты готов?" not in out)
    check("Найдено предложений: 2" in out)
    out = run(["7", str(path), "20", "0"])
    check("Подходящих предложений нет." in out)
    out = run(["7", str(path), "0", "0"])
    check("Количество слов должно быть положительным" in out)
out = run(["7", "missing-file-for-test.txt", "3", "0"])
check("Не удалось открыть или прочитать файл" in out)
out = run([])
check("Программа завершена." in out)
print(f"CLI_CHECKS_PASSED={checks}")
