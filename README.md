# Sistemi i Pagave (Projekt-Gr.39)

Program në C++ për menaxhimin e pagave të punëtorëve. Llogarit pagën bruto (me orë shtesë), kontributin pensional, tatimin dhe pagën neto, dhe tregon tabelën e pagave dhe statistikat. Projekt grupor për lëndën *Veglat bazë softuerike* (Projekti 4), Fakulteti i Inxhinierisë Elektrike dhe Kompjuterike, Universiteti i Prishtinës "Hasan Prishtina".

## Veçoritë
- Shto, kërko, ndrysho dhe fshij punëtorë (nuk lejohen emra të përsëritur)
- Llogaritja e pagës: orët mbi 160 në muaj paguhen 1.5 herë më shumë, plus bonusi mujor
- Kontribut pensional 5% dhe tatim progresiv (norma të thjeshtuara për qëllime mësimore)
- Tabelë e pagave, renditje sipas pagave neto dhe statistika (totali, mesatarja, më i paguari)
- Raport me punëtorët që kanë pagë mbi mesataren

## Si ta nisësh projektin lokalisht
1. Instalo një kompajler të C++ (p.sh. g++).
2. Klono repository-n:
   ```
   git clone https://github.com/rinisgjonbalaj/Projekt-Gr.39.git
   cd Projekt-Gr.39
   ```
3. Kompajlo:
   ```
   g++ -std=c++11 main.cpp punetoret.cpp llogaritjet.cpp raportet.cpp -o pagat
   ```
4. Ekzekuto:
   ```
   ./pagat        (në Windows: pagat.exe)
   ```

## Struktura e projektit
| Skedari | Qëllimi |
|---------|---------|
| `paga.h` | Struktura `Punetori`, konstantet dhe deklarimet e funksioneve |
| `main.cpp` | Menyja dhe cikli kryesor |
| `punetoret.cpp` | Shtimi, kërkimi, ndryshimi dhe fshirja e punëtorëve |
| `llogaritjet.cpp` | Paga bruto (me bonus), kontributi, tatimi dhe paga neto |
| `raportet.cpp` | Tabela, statistikat, renditja dhe raporti mbi mesataren |

## Si të kontribuosh
1. Klono repository-n.
2. Krijo një degë (branch): `git checkout -b feature/emri-i-ndryshimit`
3. Bëj ndryshimet dhe bëj commit me mesazh të qartë.
4. Bëj push të degës dhe hap një Pull Request drejt `main`.
5. Një anëtar tjetër e rishikon (code review), shkruan koment dhe e bashkon (merge).

## Ekipi
- Rinis Gjonbalaj
- Diar Keka
- Eljon Maksutaj
- Ardit Ukaj
