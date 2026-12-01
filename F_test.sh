#!/bin/bash
# Функциональное тестирование сервера. Единственный файл отчёта — test.log
SRV=./server
CLI="python3 ft_client.py"
LOG=test.log
DB=ft_base.conf
J1=.ft_j1.tmp

[ -x "$SRV" ] || { echo "Нет $SRV. Выполни: make server"; exit 1; }
cleanup(){ rm -f "$DB" "$J1" notfound.conf; }
trap cleanup EXIT

: > "$LOG"
say(){ printf '%s\n' "$*" >> "$LOG"; }
hdr(){ say "=========================="; say "Тест $1: $2"; }
run(){ say "\$ $*"; "$@" >> "$LOG" 2>&1; say "Код возврата: $?"; }
start(){ : > "$J1"; "$SRV" -r -b "$DB" -l "$J1" -p "$1" >> "$LOG" 2>&1 & SPID=$!; sleep 0.5; }
stop(){ kill -TERM "$SPID" 2>/dev/null; wait "$SPID" 2>/dev/null; }
alive(){ kill -0 "$SPID" 2>/dev/null && say "Сервер работает" || say "ВНИМАНИЕ: сервер завершился"; }
jrnl(){ say "--- журнал сервера ---"; cat "$1" >> "$LOG" 2>/dev/null; rm -f "$1"; }

say "===== Функциональное тестирование сервера ====="
printf '# тестовая база\nstudent:P@ssw0rd\n' > "$DB"

hdr 1 "Вывод справки без параметров"
run "$SRV"

hdr 2 "Вывод справки с ключом -h"
run "$SRV" -h

hdr 3 "Сообщение об ошибке при неизвестном параметре"
run "$SRV" -r -x

hdr 4 "Отсутствие файла базы клиентов"
rm -f notfound.conf "$J1"
run "$SRV" -r -b notfound.conf -l "$J1"
jrnl "$J1"

hdr 5 "Корректный сеанс с клиентом"
start 33341
run $CLI -p 33341 -c ok -v "1,2,3"
alive; stop; jrnl "$J1"

hdr 6 "Ошибка аутентификации: неверный пароль"
start 33342
run $CLI -p 33342 -c badpass
alive; stop; jrnl "$J1"

hdr 7 "Обрыв соединения клиентом"
start 33343
run $CLI -p 33343 -c close
alive; stop; jrnl "$J1"

hdr 8 "Переполнение суммы квадратов"
start 33344
run $CLI -p 33344 -c ok -v "65535,65535"
alive; stop; jrnl "$J1"

hdr 9 "Устойчивость: 50 последовательных сеансов со сбоями"
start 33345
ok=0
for i in $(seq 1 50); do
  if   [ $((i % 5)) -eq 0 ]; then $CLI -p 33345 -c badpass >> "$LOG" 2>&1
  elif [ $((i % 7)) -eq 0 ]; then $CLI -p 33345 -c close   >> "$LOG" 2>&1
  else $CLI -p 33345 -c ok -v "1,2,3" >> "$LOG" 2>&1 && ok=$((ok+1)); fi
done
say "Корректных сеансов успешно: $ok из 34"
say "Записей 'Успешный вход': $(grep -c 'Успешный вход' "$J1")"
alive; stop; jrnl "$J1"

say "===== Тестирование завершено ====="
