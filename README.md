# Echipa 13: Macao.cmd- Macao

Joc de cărți Macao realizat în C++ pentru proiectul de Inginerie Software. Un jucător joacă împotriva unui bot, iar interfața grafică este realizată cu SFML.

## Funcționalități

- Pachet standard de 52 de cărți, fără jokeri.
- Fiecare participant primește câte 5 cărți la începutul jocului.
- Cărțile pot fi jucate dacă se potrivesc după semn sau rang.
- Cărți speciale:
  - **2 și 3** – acumulează penalizarea de tras cărți;
  - **4** – sare tura următorului jucător;
  - **As** – permite alegerea semnului.
- Anunțul „Macao”.
- Joc împotriva unui bot cu strategie de bază.
- Interfața primește notificări de la logica jocului prin pattern-ul Observer.
- Interfață grafică și efecte audio realizate cu SFML.

> Regulile pot varia între grupuri. Jocul urmează regulile stabilite pentru acest proiect. Jokerii nu sunt incluși în versiunea curentă.

## Arhitectura soluției

Soluția Visual Studio este organizată în trei proiecte:

| Proiect | Tip | Responsabilitate |
|---|---|---|
| `MacaoLogic` | C++ Static Library | API-ul public și regulile jocului |
| `MacaoUI` | Aplicație C++ cu SFML | Interfață grafică, input, randare și sunet |
| `MacaoTests` | Google Test și Google Mock | Testarea logicii jocului |

Dependențele dintre proiecte:

```text
MacaoUI     ─────► MacaoLogic
MacaoTests  ─────► MacaoLogic
MacaoLogic  ──────► nimic
```

`MacaoLogic` nu depinde de SFML, GTest sau GMock. Interfața folosește API-ul logicii și primește notificări prin Observer.

## Tehnologii

- C++
- Visual Studio
- SFML 2.5.1, inclusiv modulul Audio
- Google Test
- Google Mock

## Cerințe

- Visual Studio cu suport pentru C++.
- SFML 2.5.1 configurat pentru platforma folosită de proiect, de exemplu `x64`.
- Modulele SFML Graphics, Window, System și Audio configurate pentru `MacaoUI`.
- Google Test și Google Mock configurate pentru `MacaoTests`.
- Fișierele DLL necesare SFML să fie accesibile aplicației la rulare.

## Construire în Visual Studio

1. Deschideți `MacaoGame.sln`.
2. Selectați configurația și platforma configurate pentru dependențe, de exemplu `Debug | x64`.
3. Verificați setările SFML pentru proiectul `MacaoUI`, inclusiv modulele Graphics, Window, System și Audio.
4. Selectați **Build → Build Solution**.
5. Pentru teste, deschideți **Test → Test Explorer** și selectați **Run All Tests**.

Numele fișierelor `.lib` și `.dll` depind de metoda de instalare și configurare a SFML. Folosiți fișierele potrivite instalării SFML 2.5.1 folosite de echipă.

## Rulare

Setați `MacaoUI` ca proiect de pornire și rulați aplicația din Visual Studio.

Fonturile, texturile și sunetele trebuie să fie în locațiile așteptate de aplicație sau copiate în directorul de output la build.

## Teste

Testele din `MacaoTests` verifică, printre altele:

- pachetul și mâna de cărți;
- regulile de potrivire;
- efectele cărților speciale și penalizările;
- strategia botului;
- notificările Observer;
- fluxurile principale ale jocului.

## Diagrame UML

Diagramele proiectului se găsesc în directorul `Docs/`:

- `use-case-diagram` – actorii și cazurile de utilizare;
- `class-diagram` – clasele, interfețele, enum-urile și relațiile dintre ele.

În diagrama de clase, elementele API-ului public sunt evidențiate distinct.

## Structura proiectului

```text
MacaoGame/
├── MacaoGame.sln
├── MacaoLogic/
├── MacaoUI/
├── MacaoTests/
├── Assets/
│   ├── textures/
│   ├── sounds/
│   └── fonts/
├── Diagrams/
└── README.md
```

## Echipa

- Preda Cristian-Andrei (Logica jocului și partea de diagrame)
- Lupu Mario-Daniel (partea de UI și asset-uri)
- Vișinoiu Darius-Gabriel (partea de teste a jocului)
