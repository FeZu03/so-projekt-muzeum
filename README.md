# Temat 3 – Muzeum

**Autor:** Jakub Szatkowski (nr albumu: 158087)\
**Grupa laboratoryjna:** 5\
**Repozytorium (GitHub):** https://github.com/FeZu03/so-projekt-muzeum

## 1. Opis tematu

Muzeum jest zamknięte w każdy wtorek oraz w wybrane dni świąteczne (1 stycznia, 1 maja, 25 grudnia). W poniedziałki, czwartki, soboty i niedziele muzeum czynne jest w godzinach 9:00 – 18:00. W środy i piątki obowiązują wydłużone godziny otwarcia (nokturny) do 21:00. Opuszczanie sal wystawowych rozpoczyna się na 30 minut przed zamknięciem. Każde wyjście z budynku muzeum jest ostateczne – bilet nie uprawnia do ponownego wejścia w tym samym dniu.

Zwiedzający w różnym wieku (od 1 roku do 100 lat) przychodzą do muzeum w losowych momentach czasu. W muzeum w danym momencie czasu może znajdować się co najwyżej N osób. Wejście do muzeum odbywa się po opłaceniu biletu wstępu w kasie (K). Istnieje pewna liczba osób, które zarezerwowały online darmowy bilet (ok. 1%). Kasa kontroluje/zapisuje liczbę sprzedanych/zarezerwowanych biletów w danym dniu.

Ceny biletów i darmowy wstęp:
- Bilet standardowy: cena wynosi 22 PLN dla obywateli i mieszkańców EOG (lub 32 PLN dla osób spoza EOG).
- Darmowy wstęp: przysługuje dzieciom i młodzieży do 18. roku życia oraz młodzieży do 26. roku życia będącej obywatelami lub rezydentami Unii Europejskiej / EOG.
- Osoby uprawnione do bezpłatnego wejścia muszą zarezerwować darmową wejściówkę na konkretną godzinę online. Bez rezerwacji slotu wejście do muzeum nie będzie możliwe.
- Darmowe wieczory: muzeum można zwiedzać bezpłatnie w każdy pierwszy piątek miesiąca od 18:00 do 21:45 (z wyjątkiem lipca i sierpnia), wymagana jest jednak wcześniejsza rezerwacja darmowego biletu online.

Na wejściu obowiązuje kontrola bezpieczeństwa (skanowanie bagażu, bramki detekcyjne). Do muzeum można wnieść bagaż podręczny o maksymalnych wymiarach 55x35x20 cm. Osoby z większymi walizkami i torbami nie zostaną wpuszczone, a na miejscu nie ma dla nich przechowalni.

Ustalono następujące zasady bezpieczeństwa:
- Wejście do muzeum możliwe będzie tylko po przejściu drobiazgowej kontroli, mającej zapobiec wnoszeniu przedmiotów niebezpiecznych oraz nadmiarowego bagażu.
- Kontrola przy wejściu jest przeprowadzana równolegle na 2 stanowiskach, na każdym z nich mogą znajdować się równocześnie maksymalnie 3 osoby.
- Jeśli kontrolowana jest więcej niż 1 osoba równocześnie na stanowisku, to należy zagwarantować by były to osoby tej samej płci (nie dotyczy dzieci).
- Zwiedzający oczekujący na kontrolę może przepuścić w kolejce maksymalnie 5 innych osób. Dłuższe czekanie wywołuje jego frustrację i agresywne zachowanie, którego należy unikać za wszelką cenę.
- Dzieci poniżej 10 roku życia wchodzą do muzeum pod opieką osoby dorosłej.
- Kontrola bezpieczeństwa rejestruje wchodzących oraz niewpuszczonych zwiedzających i na bieżąco komunikuje się z kasą, aby ustalić liczbę osób, które weszły do muzeum.
- Kontrola bezpieczeństwa rejestruje wszystkich wychodzących.
- Osobom, które nie weszły do muzeum z uwagi na zbyt duży wymiar bagażu (i tylko tym) i mają zakupiony bilet, kasa może zwrócić pieniądze pod warunkiem, że zgłoszą się ponownie do kasy i zwrócą bilet. Bilet ten może być następnie sprzedany innym zwiedzającym.

Po wydaniu przez dyrektora polecenia (sygnał1) pracownicy na stanowiskach kontroli bezpieczeństwa wstrzymują wpuszczanie zwiedzających do muzeum. Po wydaniu przez dyrektora polecenia (sygnał2) pracownicy wznawiają wpuszczanie zwiedzających. Po wydaniu przez dyrektora polecenia (sygnał3) wszyscy zwiedzający opuszczają muzeum – w momencie gdy wszyscy zwiedzający opuścili muzeum, pracownik techniczny wysyła informację do dyrektora.

Napisz odpowiednie programy dyrektora muzeum, kasjera, pracownika technicznego i zwiedzającego. Raport z przebiegu symulacji (logi) zapisać w pliku (plikach) tekstowym.


## Doprecyzowanie założeń

- Darmowy wieczór w pierwszy piątek miesiąca trwa do 21:00, a opuszczanie sal rozpoczyna  się o 20:30.
- Jeśli ten dzień wypada w święto, muzeum pozostaje zamknięte.
- Udział darmowych rezerwacji online (domyślnie ok. 1%) jest parametrem symulacji.
- Posiadacz rezerwacji przychodzi w godzinie swojego slotu.
- Granice wieku „do 18.” i „do 26. roku życia” są rozumiane włącznie.
- Dzieckiem (także w zasadzie płci) jest osoba poniżej 10 roku życia; jeden opiekun ma jedno dziecko.
- Dziecko i opiekun zajmują dwa miejsca, wchodzą i wychodzą razem; odmowa wejścia jednej z tych osób dotyczy obu.
- Dziecko i opiekun mają jeden wspólny bagaż.

## Założenia projektowe

- Dyrektor uruchamia pozostałe procesy (`fork` + `exec`), bo musi znać ich PID-y do sygnałów.
- Wszystkie procesy zapisują logi do wspólnego pliku `logs.txt` (moduł `log.c`).
- `spawn_process` blokuje `SIGUSR1` i `SIGTERM` przed `fork()`, dzięki czemu każdy uruchamiany proces ma ochronę od samego startu. Sygnał, który dotrze za wcześnie, nie przerywa działania procesu, tylko czeka na obsługę. Dyrektor po `fork()` przywraca swoją maskę.
- Liczbę zwiedzających podaje się jako argument dyrektora. Dyrektor sprawdza ją, zanim uruchomi jakikolwiek proces.
- Maksymalna liczba zwiedzających to limit procesów użytkownika (`RLIMIT_NPROC`) minus zapas 1000 na pozostałe procesy.