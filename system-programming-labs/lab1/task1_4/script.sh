echo "Шаг 1: Запустим 'cat' в фоне и проверим PID"
# Запускаем cat в фоне
cat &
CAT_PID=$!
echo "PID запущенного cat: $CAT_PID"

# Ждём немного, чтобы процесс точно запустился
sleep 2

echo "Шаг 2: Останавливаем процесс SIGSTOP"
kill -STOP $CAT_PID

# Проверяем статус процесса через ps
echo "Текущий статус процесса (должен быть T):"
ps -o pid,stat,cmd -p $CAT_PID

sleep 2

echo "Шаг 3: Возобновляем процесс SIGCONT"
kill -CONT $CAT_PID

sleep 2

echo "Шаг 4: Завершаем процесс SIGTERM"
kill -TERM $CAT_PID
wait $CAT_PID 2>/dev/null

echo "Все шаги завершены."
