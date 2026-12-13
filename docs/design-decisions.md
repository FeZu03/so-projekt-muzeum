# Założenia projektowe

## Ogólne
- Dyrektor uruchamia kasjera, technika i generator, a generator uruchamia zwiedzających (`fork` + `exec`).
- Wszystkie procesy piszą do jednego pliku `logs.txt`. Plik jest otwierany z `O_APPEND`, żeby wpisy się nie nadpisywały.
- `spawn_process` blokuje `SIGUSR1` i `SIGTERM` przed `fork()`, żeby sygnał wysłany za wcześnie nie przerwał nowego procesu.
- Dyrektor przed uruchomieniem procesów sprawdza, czy liczba zwiedzających jest poprawną liczbą, większą od 0 i mieści się w limicie.
- Limit zwiedzających to `RLIMIT_NPROC` - 1000, zapas zostawiam na inne procesy użytkownika. Torus zezwala na maksymalnie 5010 procesów, więc zwiedzających może być najwyżej 4010.

## Generator
- Generator najpierw czeka losowy czas, a dopiero potem tworzy zwiedzającego, więc po ostatnim nie ma niepotrzebnej przerwy.
- Zakres przerwy ustawiają stałe `ARRIVAL_DELAY_MIN_MS` i `ARRIVAL_DELAY_MAX_MS` w `common.h`.
- Do czekania używam `nanosleep()`, więc nie ma aktywnego czekania.
- Ziarno losowania to `time(NULL) + getpid()`, ustawiane raz na początku generatora.