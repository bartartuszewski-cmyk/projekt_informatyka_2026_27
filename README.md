# projekt_informatyka_2026_27

Autor: Bartosz Artuszewski
Laboratorium informatyki 2026/27

Gra Arkanoid napisana w C++ z użyciem biblioteki SFML. Zadanie jest proste: trzeba odbijać piłkę paletką i zbić wszystkie bloki na górze ekranu, zanim piłka spadnie na dół.

## Co jest w programie
Jest proste menu z czterema opcjami: nowa gra, wczytanie zapisu, podgląd liczby wygranych i wyjście. W trakcie rozgrywki można w dowolnym momencie zapisać stan gry do pliku `zapis.txt`. Do pliku trafia pozycja paletki, położenie i prędkość piłki oraz lista niezbijanych jeszcze bloków wraz z ich punktami życia. Liczba wygranych rund zapisuje się osobno w pliku `wyniki.txt`. Bloki mają od 1 do 3 punktów życia i zmieniają kolor po każdym trafieniu.

## Sterowanie
* Menu: strzałki góra/dół do wyboru, Enter do zatwierdzenia.
* Gra: A/D albo strzałki lewo/prawo przesuwają paletkę.
* Z: zapis gry do `zapis.txt`.
* Esc: powrót do menu (działa w grze i w ekranie wyników).

## Pliki w projekcie
* `main.cpp` - pętla główna, obsługa klawiatury, przełączanie ekranów oraz odczyt i zapis pliku `wyniki.txt`.
* `Game.h` / `Game.cpp` - logika gry, układanie bloków na planszy, ruch, kolizje z blokami i rysowanie.
* `GameState.h` / `GameState.cpp` - zapis i odczyt stanu rozgrywki z pliku tekstowego.
* `Menu.h` / `Menu.cpp` - rysowanie menu i przesuwanie zaznaczenia.
* `paletka.h` / `paletka.cpp` - klasa paletki i pilnowanie, żeby nie wyszła poza okno.
* `pilka.h` / `pilka.cpp` - ruch piłki i odbicia od ścian oraz paletki.
* `stone.h` / `stone.cpp` - bloki dziedziczące po `sf::RectangleShape`, ich wytrzymałość i zmiana kolorów.

## Jak działa kod

### Stany programu (`main.cpp`)
Do przełączania między menu, grą, wynikami i wyjściem służy `enum class GameStateMode { Menu, Playing, Scores, Exiting }`. W pętli okna program sprawdza aktualny stan. W menu obsługuje strzałki i Enter, w trakcie gry wywołuje `game.update(dt)`, a przy wygranej lub przegranej cofa do menu. Przy wygranej dodatkowo podbija licznik i nadpisuje `wyniki.txt`.

### Kolizje piłki z blokami (`Game::update`)
Dla każdego bloku program szuka punktu na jego krawędzi położonego najbliżej środka piłki za pomocą `std::clamp`:

```cpp
float closestX = std::clamp(m_pilka.getX(), bounds.position.x, bounds.position.x + bounds.size.x);
float closestY = std::clamp(m_pilka.getY(), bounds.position.y, bounds.position.y + bounds.size.y);
```

Gdy odległość od środka piłki do tego punktu jest mniejsza lub równa promieniowi ($dx^2 + dy^2 \le r^2$), zaliczane jest trafienie. Jeśli większa jest różnica w osi X (`std::abs(dx) > std::abs(dy)`), piłka odbija się w poziomie (`bounceX()`). W przeciwnym razie odbija się w pionie (`bounceY()`). Zniszczony blok jest usuwany z wektora `m_bloki`.

### Odbicia od ścian i paletki (`pilka.cpp`)
Metoda `collideWalls` sprawdza lewą, prawą i górną krawędź okna. Po odbiciu cofa piłkę na sam brzeg, żeby nie utknęła poza planszą. W `collidePaddle` program sprawdza, czy środek piłki jest w zakresie szerokości paletki i czy jej dół przechodzi przez górną krawędź paletki. Po odbiciu współrzędna `y` jest ustawiana tuż nad paletką (`topEdge - radius`).

### Kolory bloków (`stone.cpp`)
Klasa `Stone` trzyma statyczną tablicę kolorów `m_colorLUT`. Indeks tablicy to po prostu liczba punktów życia (`m_punktyZycia`), więc po trafieniu wystarczy podmienić kolor z tablicy zamiast pisać `if` albo `switch`:
* 3 HP: niebieski (`sf::Color::Blue`)
* 2 HP: żółty (`sf::Color::Yellow`)
* 1 HP: czerwony (`sf::Color::Red`)
* 0 HP: przezroczysty, blok zostaje oznaczony jako zniszczony.

### Zapis i odczyt (`GameState.cpp`)
`GameState` pośredniczy między obiektami gry a plikiem tekstowym:
* `capture()` zbiera pozycję paletki, położenie i prędkość piłki oraz wszystkie niezniszczone bloki do wektora struktur `BlockData`.
* `saveToFile()` i `loadFromFile()` zapisują i czytają dane w prostym formacie tekstowym (`PADDLE x y`, `BALL x y vx vy`, `BLOCKS_COUNT n`, a dalej linie `x y hp`).
* `apply()` ustawia obiekty w grze na podstawie wczytanych danych.

## Wymagania
Do skompilowania potrzebny jest kompilator C++ oraz biblioteka SFML. Do napisów w menu i na ekranie wyników program ładuje czcionkę z `C:/Windows/Fonts/arial.ttf`.