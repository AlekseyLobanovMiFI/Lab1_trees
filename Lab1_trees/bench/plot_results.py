"""Графики ЛР-1 по results.csv (его пишет bench.exe).

Запуск из корня папки:   python bench/plot_results.py [путь_к_results.csv]
Картинки сохраняются в папку plots/. Нужен matplotlib: pip install matplotlib
"""
import csv
import os
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

CSV_PATH = sys.argv[1] if len(sys.argv) > 1 else os.path.join("build", "results.csv")
OUT_DIR = "plots"

NAMES = {"bst": "обычное дерево", "avl": "АВЛ-дерево", "set": "множество",
         "random": "случайный вход", "ascending": "по возрастанию", "descending": "по убыванию"}


def load(path):
    data = {}   # (structure, input, operation) -> [(n, ms)]
    with open(path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            key = (row["structure"], row["input"], row["operation"])
            data.setdefault(key, []).append((int(row["n"]), float(row["ms"])))
    for points in data.values():
        points.sort()
    return data


def plot(data, lines, title, filename, note=None):
    """lines: список (ключ, подпись, стиль линии)."""
    fig, ax = plt.subplots(figsize=(8, 5.5))
    for key, label, style in lines:
        if key not in data:
            continue
        ns = [n for n, _ in data[key]]
        ms = [max(t, 1e-3) for _, t in data[key]]
        ax.plot(ns, ms, style, marker="o", markersize=4, label=label)
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel("количество элементов n")
    ax.set_ylabel("время, мс")
    ax.set_title(title)
    ax.grid(True, which="both", alpha=0.3)
    ax.legend()
    if note:
        fig.text(0.01, 0.01, note, fontsize=8, alpha=0.8)
    fig.tight_layout(rect=(0, 0.04 if note else 0, 1, 1))
    path = os.path.join(OUT_DIR, filename)
    fig.savefig(path, dpi=120)
    plt.close(fig)
    print("сохранено:", path)


def main():
    if not os.path.exists(CSV_PATH):
        print("нет файла", CSV_PATH, "— сначала запустите bench.exe")
        return 1
    os.makedirs(OUT_DIR, exist_ok=True)
    data = load(CSV_PATH)

    for op, title in (("build", "Построение дерева (n вставок)"),
                      ("find", "Поиск n ключей")):
        lines = []
        for struct, style in (("bst", "-"), ("avl", "--")):
            for inp in ("random", "ascending", "descending"):
                lines.append(((struct, inp, op), NAMES[struct] + ", " + NAMES[inp], style))
        plot(data, lines, title, op + ".png",
             "Обычное дерево на упорядоченном входе вырождается в цепочку: O(n^2). "
             "АВЛ — O(n log n) на любом входе.")

    plot(data, [(("avl", "random", op), op, "-") for op in ("map", "where", "reduce")],
         "map / where / reduce (АВЛ-дерево)", "functional.png",
         "reduce — один проход O(n); map и where строят новое дерево: O(n log n).")

    lines = []
    for inp, style in (("random", "-"), ("ascending", "--")):
        lines += [(("avl", inp, "traverse"), "рекурсивный обход, " + NAMES[inp], style),
                  (("avl", inp, "threaded_walk"), "перебор по прошивке, " + NAMES[inp], style),
                  (("avl", inp, "thread"), "построение прошивки, " + NAMES[inp], style)]
    plot(data, lines, "Полный перебор: обход против прошивки", "traversal.png",
         "Всё O(n). Скорость перебора по прошивке зависит от того, как узлы лежат в памяти.")

    plot(data, [(("set", "random", op), op, "-") for op in ("union", "intersection")],
         "Операции над множествами", "sets.png", "Ожидаемо O(n log n).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
