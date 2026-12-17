from storage import MemoryStorage
from modules.validator import validate_transaction
from modules.analytics import calculate_totals, expenses_by_category
from modules.exporter import export_to_csv, export_to_json

def run():
    db = MemoryStorage()
    while True:
        print("\n=== FinTrack ===")
        print("1. Добавить операцию | 2. Список | 3. Аналитика | 4. Экспорт | 0. Выход")
        cmd = input("Выбор: ").strip()
        if cmd == "1":
            title = input("Название: ")
            try:
                amount = float(input("Сумма: "))
            except ValueError:
                print("Ошибка: введите корректное число для суммы.")
                continue
            category = input("Категория: ")
            tx_type = input("Тип (income/expense): ").strip()
            is_valid, message = validate_transaction(title, amount, category, tx_type)
            if not is_valid:
                print(message)
                continue
            db.add(title.strip(), amount, category.strip(), tx_type)
            print("Сохранено.")
        elif cmd == "2":
            for t in db.get_all():
                print(f"[{t.id}] {t.tx_type.upper()}: {t.title} - {t.amount:.2f} ({t.category})")
        elif cmd == "3":
            txs = db.get_all()
            totals = calculate_totals(txs)
            print(f"Доход: {totals['income']:.2f}")
            print(f"Расход: {totals['expense']:.2f}")
            print(f"Баланс: {totals['balance']:.2f}")
            by_cat = expenses_by_category(txs)
            if by_cat:
                print("Расходы по категориям:")
                for cat, total in by_cat.items():
                    print(f"  {cat}: {total:.2f}")
        elif cmd == "4":
            fmt = input("Формат (csv/json): ").strip().lower()
            filepath = input("Путь к файлу: ").strip()
            if fmt == "csv":
                export_to_csv(db.get_all(), filepath)
                print(f"Экспортировано в {filepath}")
            elif fmt == "json":
                export_to_json(db.get_all(), filepath)
                print(f"Экспортировано в {filepath}")
            else:
                print("Ошибка: поддерживаются только форматы csv и json.")
        elif cmd == "0":
            break

if __name__ == "__main__":
    run()
