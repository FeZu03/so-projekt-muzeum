#ifndef COMMON_H
#define COMMON_H

/* ---- Godziny otwarcia (minuty od północy) ---- */
#define OPEN_MIN             (9 * 60)
#define CLOSE_MIN_NORMAL     (18 * 60)
#define CLOSE_MIN_LATE       (21 * 60)   /* środa, piątek i darmowy wieczór */
#define LEAVING_BEFORE_CLOSE 30          /* opuszczanie sal zaczyna się 30 min przed zamknięciem */

/* ---- Dni tygodnia (indeks używany przez zegar symulacji) ---- */
enum day_of_week {
    DAY_MON = 0, DAY_TUE, DAY_WED, DAY_THU, DAY_FRI, DAY_SAT, DAY_SUN
};

/* ---- Ceny biletów (PLN) ---- */
#define PRICE_EEA       22   /* obywatele i mieszkańcy EOG */
#define PRICE_NON_EEA   32   /* osoby spoza EOG */

/* ---- Wiek zwiedzających ---- */
#define AGE_MIN          1
#define AGE_MAX          100
#define CHILD_MAX_AGE    9    /* dziecko = poniżej 10 lat, wchodzi tylko z dorosłym */
#define FREE_MAX_AGE_ALL 18   /* darmowy wstęp dla wszystkich do 18 lat włącznie */
#define FREE_MAX_AGE_EEA 26   /* darmowy wstęp dla osób z EOG do 26 lat włącznie */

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

#endif /* COMMON_H */