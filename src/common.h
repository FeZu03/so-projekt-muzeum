#ifndef COMMON_H
#define COMMON_H

#include <signal.h>
#include <stdbool.h>

/* ---- Godziny otwarcia (minuty od północy) ---- */
#define OPEN_MIN             (9 * 60)
#define CLOSE_MIN_NORMAL     (18 * 60)
#define CLOSE_MIN_LATE       (21 * 60)   /* środa, piątek i darmowy wieczór */
#define LEAVING_BEFORE_CLOSE 30          /* opuszczanie sal zaczyna się 30 min przed zamknięciem */
#define FREE_EVENING_START   (18 * 60)   /* darmowy wieczór: pierwszy piątek miesiąca od 18:00 */
#define SLOT_LEN_MIN         60          /* długość slotu rezerwacji online */

/* ---- Dni tygodnia (indeks używany przez zegar symulacji) ---- */
enum day_of_week {
    DAY_MON = 0, DAY_TUE, DAY_WED, DAY_THU, DAY_FRI, DAY_SAT, DAY_SUN
};

/* ---- Dni zamknięcia i darmowe wieczory ----
 * day = dzień miesiąca 1..31, month = miesiąc 1..12 */
static inline bool is_holiday(int day, int month)
{
    return (day == 1 && month == 1) || (day == 1 && month == 5) || (day == 25 && month == 12);
}

/* muzeum zamknięte: każdy wtorek i święta */
static inline bool is_closed(int day, int month, enum day_of_week dow)
{
    return dow == DAY_TUE || is_holiday(day, month);
}

/* darmowy wieczór: pierwszy piątek miesiąca, bez lipca i sierpnia, nie w święto */
static inline bool is_free_evening(int day, int month, enum day_of_week dow)
{
    return dow == DAY_FRI && day <= 7 && month != 7 && month != 8 && !is_holiday(day, month);
}

/* ---- Ceny biletów (PLN) ---- */
#define PRICE_EEA       22   /* obywatele i mieszkańcy EOG */
#define PRICE_NON_EEA   32   /* osoby spoza EOG */

/* ---- Wiek zwiedzających ---- */
#define AGE_MIN          1
#define AGE_MAX          100
#define CHILD_MAX_AGE    9    /* dziecko = poniżej 10 lat, wchodzi tylko z dorosłym */
#define FREE_MAX_AGE_ALL 18   /* darmowy wstęp dla wszystkich do 18 lat włącznie */
#define FREE_MAX_AGE_EEA 26   /* darmowy wstęp dla osób z EOG do 26 lat włącznie */
#define GUARDIAN_MIN_AGE 18   /* opiekun dziecka musi być pełnoletni */

/* ---- Limit bagażu podręcznego (cm) ---- */
#define BAG_MAX_X 55
#define BAG_MAX_Y 35
#define BAG_MAX_Z 20

/* ---- Kontrola bezpieczeństwa ---- */
#define SECURITY_POSTS   2    /* dwa stanowiska pracujące równolegle */
#define POST_CAPACITY    3    /* maks. liczba osób na jednym stanowisku naraz */
#define MAX_OVERTAKES    5    /* ile osób może przepuścić oczekujący w kolejce */

/* ---- Grupy zwiedzających ---- */
#define MAX_PARTY_SIZE   2    /* dorosły sam albo dorosły + dziecko */
#define MIN_N            MAX_PARTY_SIZE   /* N musi pomieścić parę */

/* ---- Polecenia dyrektora ---- */
#define SIG_STOP_ENTRY   SIGUSR1   /* sygnał1: wstrzymanie wpuszczania */
#define SIG_RESUME_ENTRY SIGUSR2   /* sygnał2: wznowienie wpuszczania */
#define SIG_EVACUATE     SIGRTMIN  /* sygnał3: ewakuacja */

#define PROCESS_RESERVE  1000 // zapas na inne procesy


/* ---- Generator zwiedzających ---- */
#define ARRIVAL_DELAY_MIN_MS 100   /* najkrótsza przerwa między przyjściami zwiedzających (ms) */
#define ARRIVAL_DELAY_MAX_MS 500   /* najdłuższa przerwa między przyjściami zwiedzających (ms) */

#endif /* COMMON_H */