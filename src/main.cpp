#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <vector>

// ==========================================
// CONFIGURATION
// ==========================================
const int LCD_ADDR = 0x27;
const int LCD_COLS = 16;
const int LCD_ROWS = 2;

// I2C Pins for ESP32-C3 Super Mini
const int PIN_SDA = 8;
const int PIN_SCL = 9;

// Button Pin (Connect between GPIO 5 and GND)
const int PIN_BUTTON = 5;

// Timing configuration
const unsigned long AUTO_CHANGE_INTERVAL = 12UL * 60 * 60 * 1000; // 12 hours
unsigned long lastChangeTime = 0;

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

// ==========================================
// POLISH CHARACTERS BITMAPS
// ==========================================
// We have 8 slots (0-7).
// Priority: ą, ć, ę, ł, ń, ś, ź, ż.
// 'ó' will be mapped to 'o' to save a slot.
byte char_a[8] = {0x00, 0x00, 0x0E, 0x01, 0x0F, 0x11, 0x0F, 0x02};  // ą (0)
byte char_c[8] = {0x02, 0x04, 0x0E, 0x10, 0x10, 0x11, 0x0E, 0x00};  // ć (1)
byte char_e[8] = {0x00, 0x00, 0x0E, 0x11, 0x1F, 0x10, 0x0E, 0x02};  // ę (2)
byte char_l[8] = {0x0C, 0x04, 0x06, 0x04, 0x0C, 0x04, 0x0E, 0x00};  // ł (3)
byte char_n[8] = {0x02, 0x04, 0x16, 0x19, 0x11, 0x11, 0x11, 0x00};  // ń (4)
byte char_s[8] = {0x02, 0x04, 0x0E, 0x10, 0x0E, 0x01, 0x1E, 0x00};  // ś (5)
byte char_z1[8] = {0x02, 0x04, 0x1F, 0x02, 0x04, 0x08, 0x1F, 0x00}; // ź (6)
byte char_z2[8] = {0x04, 0x00, 0x1F, 0x02, 0x04, 0x08, 0x1F, 0x00}; // ż (7)

// ==========================================
// MESSAGES LIST
// ==========================================
const std::vector<String> messages = {"Nie, Nadia, przyciągasz cuda!",
                                      "Jasna noc, Nadia",
                                      "Nadia, jasny uśmiech",
                                      "Nadia, dobra nitka losu",
                                      "Prosta, Nadia, magia",
                                      "Dziś Twój czas, Nadia",
                                      "Nadia, dzień jest jasny",
                                      "Wraca jasność, Nadia!",
                                      "Wszystko, Nadia, gra",
                                      "Nadia, ciepłe słowa",
                                      "Nadia, masz szczęśliwy dzień",
                                      "Ciepły, Nadia, wiatr",
                                      "Krok, Nadia, da efekt",
                                      "Dobro, Nadia, wróci",
                                      "Dzień, Nadia, Ci sprzyja dziś",
                                      "Ktoś, Nadia, poda rękę",
                                      "Nadia, dziś masz spokój",
                                      "Dobro blisko, Nadia",
                                      "Lekki, Nadia, dzień",
                                      "Wszystko, Nadia, ma tempo",
                                      "Los sprzyja, Nadia",
                                      "Zaufaj, Nadia, sobie!",
                                      "Blask, Nadia, w Tobie rośnie",
                                      "To, Nadia, dobry znak!",
                                      "Nadia, dobry plan",
                                      "Urok działa dziś, Nadia",
                                      "Jednorożec, Nadia, już biegnie",
                                      "Znajdziesz, Nadia, sens",
                                      "Śmiech, Nadia, to zdrowie",
                                      "Nadia, uśmiech to klucz",
                                      "Iskry, Nadia, lecą!",
                                      "Nadia, proste szczęście",
                                      "Jesteś, Nadia, bliżej światła",
                                      "Więcej, Nadia, radości",
                                      "Nadia, fake it till you make it",
                                      "Nadia, ufaj sobie",
                                      "Dziś będzie lekko, Nadia",
                                      "Nie, Nadia, królowa życia!",
                                      "Miła chwila, Nadia",
                                      "Nadia, spokój wygra",
                                      "Magia, Nadia, jest tu",
                                      "Nadia, dobry wybór!",
                                      "Dobra energia, Nadia",
                                      "Nadia, zjedz ciastko!",
                                      "Nadia, Twoja cierpliwość wygra",
                                      "Ogień, Nadia, w Tobie!",
                                      "Dzień, Nadia, się rozjaśni",
                                      "Nadia, miękki spokój",
                                      "Nadia, więcej ciepła",
                                      "Wróci, Nadia, szybko do Ciebie",
                                      "Nadia, pewny krok",
                                      "Omen, Nadia, jest jasny",
                                      "Burza, Nadia, mózgów",
                                      "Dobra, Nadia, zmiana już tu",
                                      "Nadia, wszystko się uda",
                                      "Nadia, lekki krok",
                                      "Dzień, Nadia, da Ci radość",
                                      "Szczęście jest tu, Nadia!",
                                      "Wszystko, Nadia, na plus",
                                      "Nadia, Twoja dobroć wygra",
                                      "Dobry, Nadia, wybór",
                                      "Nadia, dziś trafisz na harmonię",
                                      "Jesteś na dobrej drodze, Nadia!",
                                      "Jasny dzień, Nadia",
                                      "Pomysł, Nadia, na milion",
                                      "Moc, Nadia, w Tobie",
                                      "Aura, Nadia, świeci na fioletowo",
                                      "Dobra, Nadia, aura!",
                                      "Trafny, Nadia, ruch",
                                      "Radość wygra, Nadia!",
                                      "Życzliwość, Nadia, wraca",
                                      "Nadia, dobrze to czujesz",
                                      "Radość, Nadia, Cię znajdzie",
                                      "Kawa, Nadia, naprawi wszystko",
                                      "Miłe spotkanie, Nadia",
                                      "Miła równowaga, Nadia",
                                      "Dom, Nadia, Ci sprzyja",
                                      "Dziś, Nadia, się uda",
                                      "Nadia, kocyk już czeka",
                                      "Dziś się uda, Nadia",
                                      "Dobry, Nadia, smak dnia",
                                      "Nadia, znak jest dobry",
                                      "Miły znak dla Nadii",
                                      "Szczęście, Nadia, w drodze",
                                      "Radość, Nadia, tu!",
                                      "Nadia, miły klimat",
                                      "Szczęście blisko, Nadia!",
                                      "Nadia, dobry splot",
                                      "Dobry omen dziś, Nadia",
                                      "Cel jest blisko, Nadia!",
                                      "Nadia, kto rano wstaje...",
                                      "Dobra, Nadia, fala",
                                      "Nadia, omen jest łagodny",
                                      "Twój, Nadia, spokój rośnie",
                                      "Spotkasz, Nadia, dobro",
                                      "Nadia, nie dyskutuj z debilem",
                                      "Nadia, spotkasz wsparcie",
                                      "Twoja wiara rośnie, Nadia!",
                                      "Cud, Nadia, w rozmowie",
                                      "Kosmos, Nadia, Cię przytula",
                                      "Dziś, Nadia, bez diety",
                                      "Nadia, dziś Twój dzień",
                                      "Nadia, omen na plus",
                                      "Nadia, znajdziesz prostą drogę",
                                      "Nadia, korona nie uciska?",
                                      "Nadia, miła wiadomość dziś",
                                      "Idzie, Nadia, dobrze",
                                      "Miły, Nadia, finał",
                                      "Nadia, rządzisz tym dniem",
                                      "Nadia, równe tempo",
                                      "Szczęście, Nadia, w dłoni",
                                      "Dziś będzie lżej, Nadia",
                                      "Nadia, dieta od jutra",
                                      "Nadia, los da Ci spokój",
                                      "Wiatr, Nadia, czesze włosy",
                                      "Widać, Nadia, zielone światło",
                                      "Piękny dzień, Nadia",
                                      "Bądź, Nadia, odważna",
                                      "Drobny, Nadia, sukces",
                                      "Dobre, Nadia, zaskoczenie",
                                      "Niespodzianka, Nadia, na plus",
                                      "To miły dzień, Nadia!",
                                      "Ciepłe, Nadia, serce",
                                      "Bądź, Nadia, spokojna",
                                      "Nadia, nowy start",
                                      "Dobro, Nadia, wraca dziś",
                                      "Piękny, Nadia, uśmiech",
                                      "Nadia, karta kredytowa płacze",
                                      "Gwiazdy sprzyjają, Nadia",
                                      "Złoty, Nadia, dzień",
                                      "Dobro wraca, Nadia",
                                      "Daj, Nadia, sobie czas",
                                      "Nadia, trafisz na okazję",
                                      "Nadia, jesteś bliżej marzeń",
                                      "Uśmiechnij się, Nadia!",
                                      "Los, Nadia, Cię nagrodzi",
                                      "Nadia, uśmiechaj się i machaj",
                                      "Znak, Nadia, jest czytelny",
                                      "Miłe, Nadia, spotkanie",
                                      "Będzie spokojnie, Nadia!",
                                      "Wszystko, Nadia, pasuje",
                                      "Jasny plan, Nadia!",
                                      "Dobry, Nadia, impuls",
                                      "...ten, Nadia, jest niewyspany",
                                      "Dziś jest spokój, Nadia!",
                                      "Los da Ci znak, Nadia!",
                                      "Nadia, spokój w prostocie",
                                      "Nadia, podróż w czasie?",
                                      "Spokojny finał, Nadia",
                                      "Dobra, Nadia, aura",
                                      "Nadia, wraca lekkość",
                                      "Dobre światło, Nadia",
                                      "Dobry, Nadia, balans",
                                      "Nadia, dobra siła",
                                      "Zielone, Nadia, światło dziś",
                                      "Dobra aura, Nadia",
                                      "Nadia, gwiazdy sprzyjają",
                                      "Blask wraca, Nadia!",
                                      "Nadia, będzie po Twojemu",
                                      "Radość, Nadia, w prostocie",
                                      "Zjesz, Nadia, coś pysznego",
                                      "Balans, Nadia, wraca",
                                      "Miły znak, Nadia",
                                      "Dobry, Nadia, znak tu",
                                      "Nadia, dzień się układa",
                                      "Dobry, Nadia, zwrot",
                                      "Miło, Nadia, się złoży",
                                      "Sprawy, Nadia, się ułożą",
                                      "Dziś dobry splot, Nadia",
                                      "Magia w drobiazgu, Nadia",
                                      "Złap, Nadia, oddech",
                                      "Miły finał, Nadia",
                                      "Nadia, dobra godzina",
                                      "Miła rozmowa, Nadia",
                                      "Dziś miła nagroda, Nadia",
                                      "Dziś wygra spokój, Nadia",
                                      "Nadia, dobry ton dziś",
                                      "Nadia, Twoja radość rośnie",
                                      "Spokój, Nadia, w duszy",
                                      "Plan, Nadia, się domknie",
                                      "Nadia, wdzięk dnia",
                                      "Nadia, dziś tylko Netflix",
                                      "Miły, Nadia, moment",
                                      "Nadia, drzwi otwarte",
                                      "Miłość Ci sprzyja, Nadia!",
                                      "Dzień, Nadia, Cię lubi",
                                      "Złoty moment, Nadia!",
                                      "Nadia, jesteś boska!",
                                      "Szczęście mruga, Nadia",
                                      "Dziś, Nadia, masz siłę",
                                      "Kot, Nadia, przebiegnie drogę",
                                      "Dobry wiatr, Nadia",
                                      "Dobry, Nadia, wiatr!",
                                      "Nadia, prosecco to owoc",
                                      "Nadia, będzie klarownie",
                                      "Nadia, jesteś na dobrej drodze",
                                      "Nadia, dobra myśl",
                                      "Nadia, łagodny los!",
                                      "Nadia, budzik kłamie",
                                      "Miej, Nadia, to gdzieś",
                                      "Nadia, wraca radość",
                                      "Nadia, dobra wróżba",
                                      "Wszystko na plus, Nadia!",
                                      "Oddychaj lekko, Nadia!",
                                      "Dobry zwrot dziś, Nadia",
                                      "Magia, Nadia, w dłoni",
                                      "Dobry, Nadia, sygnał",
                                      "Nadia, dobra iskra",
                                      "Dobry, Nadia, obrót",
                                      "Magia, Nadia, w domu",
                                      "Słońce, Nadia, głaszcze",
                                      "Szczęście tuż-tuż, Nadia",
                                      "Trafisz, Nadia, na radość",
                                      "Miotła, Nadia, odpala silnik",
                                      "Nadia, miłe spojrzenie",
                                      "Czysta, Nadia, harmonia",
                                      "Nadia, czujesz dobry kierunek",
                                      "Będzie miło, Nadia!",
                                      "Jesteś we właściwym miejscu, Nadia!",
                                      "Będzie jasno, Nadia!",
                                      "Wszystko się uda, Nadia!",
                                      "Dobra, Nadia, pomoc",
                                      "Cud, Nadia, w detalu",
                                      "Nadia, jeszcze 5 minut",
                                      "Nadia, wróci to do Ciebie",
                                      "Jasne, Nadia, spojrzenie",
                                      "Nadia, jasność wygrywa dziś",
                                      "Spokój wraca, Nadia!",
                                      "Czas, Nadia, działa dla Ciebie",
                                      "Chowańce, Nadia, się cieszą",
                                      "Nadia, dajesz dobre znaki",
                                      "Nadia, dobra odpowiedź jest tu",
                                      "Trafisz, Nadia, w punkt!",
                                      "Dobre, Nadia, zakończenie",
                                      "Spokój, Nadia, wraca dziś",
                                      "Ciepłe słowa dziś, Nadia!",
                                      "Serce ma rację, Nadia",
                                      "Nadia, dziś masz wdzięk",
                                      "Ciepło do Ciebie, Nadia",
                                      "Nadia, dobra rada",
                                      "Nadia, dzień jest dobry",
                                      "Radość wraca, Nadia!",
                                      "Radość rośnie, Nadia",
                                      "Nadia, miły telefon",
                                      "Nadia, przyciągasz kłopoty?",
                                      "Trafny, Nadia, plan",
                                      "Ciastko, Nadia, nie tuczy dziś",
                                      "Wygrasz, Nadia, czas",
                                      "Nadia, Twoja łagodność wygra",
                                      "Dziś dobry omen, Nadia",
                                      "Zobaczysz, Nadia, tęczę",
                                      "Nadia, dziś masz luz",
                                      "Nadia, praca nie zając",
                                      "Herbata, Nadia, i kocyk",
                                      "Ciepłe, Nadia, skarpety",
                                      "Kometa, Nadia, szczęścia",
                                      "Los, Nadia, da Ci bonus",
                                      "Nadia, dobra iskra w oczach",
                                      "Dzień jest Twój, Nadia!",
                                      "Nadia, królowa dramatu?",
                                      "Ciepłe południe, Nadia",
                                      "Nadia, serce wie!",
                                      "Nadia, oddech i luz",
                                      "Nadia, dobry wiatr",
                                      "Odwagi, Nadia, lwico!",
                                      "Dobry poranek, Nadia",
                                      "Uśmiech jest z Tobą, Nadia",
                                      "Nadia, miły gest!",
                                      "Szczęśliwy znak, Nadia",
                                      "Jasny, Nadia, sygnał",
                                      "Blask wraca dziś, Nadia!",
                                      "Twój, Nadia, anioł czuwa",
                                      "To będzie miłe, Nadia",
                                      "Wszystko gra, Nadia!",
                                      "Nadia, krok da ulgę",
                                      "Nadia, rozbij ten bank",
                                      "Siła, Nadia, jest kobietą",
                                      "Nadia, dobre spojrzenie",
                                      "Cud, Nadia, w uśmiechu",
                                      "Nadia, będzie Ci miło!",
                                      "Drzwi się otwierają, Nadia",
                                      "Nadia, lewitujesz nad problemami",
                                      "Nadia, świat Ci sprzyja dziś",
                                      "Miła harmonia, Nadia",
                                      "Księżyc, Nadia, zna Twój sekret",
                                      "Miła noc, Nadia",
                                      "Złap równowagę, Nadia!",
                                      "Dzień, Nadia, jest przychylny",
                                      "Nadia, dobre słowa dziś",
                                      "Nadia, serce wie",
                                      "Złap dobry moment, Nadia!",
                                      "Nadia, znajdziesz spokój w sobie",
                                      "Dziś na plus, Nadia",
                                      "Intuicja, Nadia, Ci sprzyja",
                                      "Nadia, uda się pięknie",
                                      "Radość, Nadia, wraca dziś",
                                      "Nadia, czysta myśl dziś",
                                      "Nadia, spotkasz uśmiech",
                                      "Zaskoczy, Nadia, Cię uśmiech",
                                      "Łagodny dzień, Nadia",
                                      "Będzie lekko, Nadia!",
                                      "Eliksir, Nadia, radości",
                                      "Nadia, radosny rytm",
                                      "Światło sprzyja, Nadia",
                                      "Amulet, Nadia, działa mocno",
                                      "Ktoś, Nadia, Cię doceni",
                                      "Nadia, jasna myśl",
                                      "Nadia, ktoś Ci sprzyja",
                                      "Wygrywasz, Nadia, w cuglach",
                                      "Nadia, pójdzie po Twojemu",
                                      "Miła energia, Nadia",
                                      "Nadia, trafi się okazja",
                                      "Dobra wróżba, Nadia",
                                      "Będzie, Nadia, wsparcie",
                                      "Trafisz, Nadia, na jasność",
                                      "Nadia, dzień Cię nagrodzi",
                                      "Nadia, miła wiadomość",
                                      "Nadia, nie spiesz się",
                                      "Magiczny dzień, Nadia",
                                      "Dobro, Nadia, wraca szybko",
                                      "Nadia, mały cud dziś",
                                      "Nadia, los jest po Twojej stronie",
                                      "Zaskoczy, Nadia, Cię los",
                                      "Miłe, Nadia, słowa",
                                      "Miły gest, Nadia",
                                      "Nadia, korona Ci spadła",
                                      "Jasny, Nadia, plan",
                                      "Dziś trafisz na spokój, Nadia!",
                                      "Miły znak, Nadia!",
                                      "Jasne południe, Nadia",
                                      "Nadia, intuicja jest ostra",
                                      "Nadia, miły finał dziś",
                                      "Nadia, zrób coś miłego",
                                      "Dobra harmonia, Nadia",
                                      "Nadia, szczęście w kroku",
                                      "Dobry, Nadia, błysk",
                                      "Nadia, coś się ułoży",
                                      "Zaklęcie, Nadia, na uśmiech",
                                      "Dobra nowina, Nadia",
                                      "Wygra, Nadia, spokój",
                                      "Różdżka, Nadia, gotowa",
                                      "Nadia, dziś trafisz na jasność",
                                      "Kula, Nadia, widzi sukces",
                                      "Nadia, dobre tempo",
                                      "Nadia, dzień jest radosny",
                                      "Czas, Nadia, jest łaskawy",
                                      "Nadia, trafna rada",
                                      "Intuicja jest trafna, Nadia!",
                                      "Złap oddech, Nadia",
                                      "Wróci, Nadia, w miłej formie",
                                      "Dziś będzie miło, Nadia",
                                      "Czas, Nadia, na plus",
                                      "Dobra, Nadia, passsa",
                                      "Dziś miły gest, Nadia",
                                      "Ciepła energia, Nadia",
                                      "Dobrze, Nadia, to widać",
                                      "Dobra fala, Nadia",
                                      "Serce, Nadia, Ci sprzyja dziś",
                                      "Dziś mały cud, Nadia",
                                      "Dobra, Nadia, zmiana idzie",
                                      "Dobra rozmowa dziś, Nadia!",
                                      "Dziś dobry znak, Nadia",
                                      "Nadia, dobra kontrola",
                                      "Nadia, los Cię lubi dziś",
                                      "Dobra noc, Nadia",
                                      "Wszechświat, Nadia, notuje",
                                      "Krok, Nadia, da radość",
                                      "Jasny plan dziś, Nadia",
                                      "Nadia, miła szansa dziś",
                                      "Spokojny poranek, Nadia",
                                      "Dziś jest magia, Nadia!",
                                      "Dzień, Nadia, jest miły",
                                      "Mała, Nadia, radość",
                                      "Zyskaj, Nadia, spokój",
                                      "Blask, Nadia, w środku",
                                      "Spokój rośnie, Nadia!",
                                      "Ciepły poranek, Nadia",
                                      "Nadia, dzień jest piękny",
                                      "Drzwi, Nadia, otwarte!",
                                      "Nadia, masz tę moc!",
                                      "Zaufaj sercu, Nadia!",
                                      "Spokój, Nadia, jest mocą",
                                      "Prosta, Nadia, wygrana",
                                      "Nadia, dzień pachnie magią",
                                      "Nadia, ktoś pomoże",
                                      "Blask blisko, Nadia",
                                      "Nadia, magia w kroku",
                                      "Nadia, dajesz ciepłą energię",
                                      "Spokój blisko, Nadia!",
                                      "Dziś szczęście przyjdzie, Nadia",
                                      "Nadia, niemożliwe nie istnieje",
                                      "Miłe zaskoczenie, Nadia!",
                                      "Nadia, miły poranek",
                                      "Piękna, Nadia, chwila",
                                      "Urok dziś działa, Nadia!",
                                      "Flow, Nadia, jest z Tobą",
                                      "Pojawi, Nadia, się szansa",
                                      "Nadia, zaufaj znakowi",
                                      "Dziś trafisz w punkt, Nadia",
                                      "Medal, Nadia, za uśmiech",
                                      "Nadia, dzień na plus",
                                      "Idź łagodnie, Nadia!",
                                      "Planeta, Nadia, sprzyja",
                                      "Dobry znak, Nadia",
                                      "Nadia, bąbelki w głowie",
                                      "Nadia, dobro wraca",
                                      "Nadia, piękny znak",
                                      "Nadia, balans jest Twój",
                                      "Nadia, będzie lekko",
                                      "Czarownica, Nadia, to Ty!",
                                      "Zaufaj sobie, Nadia",
                                      "Nadia, zrób dziś coś małego",
                                      "Nadia, szczęście mruga",
                                      "Nadia, szpilki są wygodne (kłamstwo)",
                                      "Los, Nadia, sprzyja",
                                      "Dar, Nadia, od losu",
                                      "Trafisz, Nadia, dobrze",
                                      "Szczęście wygrywa dziś, Nadia!",
                                      "Zaufaj sobie, Nadia!",
                                      "Pokaż, Nadia, im wszystkim",
                                      "Nadia, dziś bądź sobą",
                                      "Intuicja wie, Nadia",
                                      "Radość jest tu, Nadia",
                                      "Nadia, dziś trafisz na znak",
                                      "Dzień, Nadia, jest łagodny",
                                      "Miłe, Nadia, zdanie dziś",
                                      "Dobro, Nadia, wraca!",
                                      "Dobry, Nadia, dzień",
                                      "Nadia, złap szczęście",
                                      "Bez, Nadia, obaw dziś",
                                      "Miły wieczór, Nadia",
                                      "Ptaki, Nadia, śpiewają Ci",
                                      "Nadia, znajdziesz miły skrót",
                                      "Nadia, bądź w świetle",
                                      "Nadia, wino to witaminy",
                                      "Nadia, dobro Cię znajdzie",
                                      "Magia, Nadia, w detalu",
                                      "Spokój, Nadia, jak w SPA",
                                      "Nadia, cudny moment",
                                      "Dobry, Nadia, ukłon losu",
                                      "Nadia, dobry znak dziś",
                                      "Miły, Nadia, smak dnia",
                                      "Przeczucie się sprawdzi, Nadia!",
                                      "Wzrośnie, Nadia, nadzieja",
                                      "Nadia, piękna chwila!",
                                      "Nadia, idź na zakupy",
                                      "Nadia, los da Ci szansę",
                                      "Dziś blask przyjdzie, Nadia",
                                      "Dziś będzie jasno, Nadia",
                                      "Dzień, Nadia, pachnie dobrze",
                                      "Nadia, udawaj, że wiesz",
                                      "Poczuj, Nadia, dumę",
                                      "Piękny znak, Nadia",
                                      "Jesteś w dobrym miejscu, Nadia!",
                                      "Dzień, Nadia, bez pośpiechu",
                                      "Dziś, Nadia, trafisz na ciepło",
                                      "Świetny nastrój, Nadia!",
                                      "Nadia, szczęście Cię znajdzie",
                                      "Nadia, los Ci sprzyja",
                                      "Nadia, lekki krok!",
                                      "Nadia, foch jest okej",
                                      "Nadia, Twoje szczęście rośnie",
                                      "Ciepły wieczór, Nadia",
                                      "Nadia, dajesz dobre światło",
                                      "Miły, Nadia, komplement",
                                      "Ciepło, Nadia, wraca!",
                                      "Nadia, świat jest po Twojej stronie",
                                      "Pomyślność, Nadia, dziś",
                                      "Uśmiech, Nadia, działa",
                                      "Nadia, masz szósty zmysł",
                                      "Nadia, bądź dzikim kotem",
                                      "Nadia, znak dla Ciebie",
                                      "To, Nadia, miły dzień!",
                                      "Miły balans, Nadia",
                                      "Nadia, miły prezent",
                                      "Oddech, Nadia, głęboki",
                                      "Miła aura, Nadia",
                                      "Nadia, miłość wygrywa dziś",
                                      "Dziś, Nadia, bądź lekka",
                                      "Wróci, Nadia, w dobrym stylu",
                                      "Miły dzień, Nadia",
                                      "Cel, Nadia, jest realny",
                                      "Nadia, kurier już jedzie",
                                      "Miły poranek, Nadia",
                                      "Miła, Nadia, chwila",
                                      "Prosto, Nadia, do celu",
                                      "Nadia, plan się uda",
                                      "Harmonia, Nadia, w duszy",
                                      "W, Nadia, sercu blask",
                                      "Nadia, wdzięczność daje radość",
                                      "Zrób, Nadia, głupią minę",
                                      "Dobry, Nadia, znak wciąż",
                                      "Nadia, blask w drodze",
                                      "Nadia, trafisz na szansę",
                                      "Dziś jest światło, Nadia!",
                                      "Zmiana na plus, Nadia!",
                                      "Dziś trafisz na prostotę, Nadia!",
                                      "Dobre iskry, Nadia!",
                                      "Dzień, Nadia, się klei",
                                      "Równowaga wraca, Nadia!",
                                      "Dobra, Nadia, wieść czeka",
                                      "Nadia, magia w oczach",
                                      "Nadia, wraca spokój",
                                      "Dobre, Nadia, zdanie dziś",
                                      "Miłe, Nadia, chwile",
                                      "Dziś dobry zwrot, Nadia",
                                      "Złap swój rytm, Nadia!",
                                      "Nadia, trafisz na dobro",
                                      "Nadia, mały sukces",
                                      "Nadia, dzień w harmonii",
                                      "To Twój dzień, Nadia!",
                                      "Dobre, Nadia, słowo czeka",
                                      "Przeczucie, Nadia, jest dobre",
                                      "Radość blisko, Nadia",
                                      "Magia, Nadia, jest w oczach",
                                      "Nadia, zrób dziś coś dla siebie",
                                      "Nadia, rzuć to wszystko",
                                      "Dobry dzień, Nadia",
                                      "Bądź, Nadia, w dobrym tonie",
                                      "Nadia, dobra myśl wraca",
                                      "Królowa, Nadia, idzie na tron",
                                      "Urok, Nadia, w Twoim głosie",
                                      "To będzie dobry dzień, Nadia",
                                      "Deszcz, Nadia, gra melodię",
                                      "Nadia, więcej spokoju",
                                      "To, Nadia, dobry dzień!",
                                      "Nadia, przyjaźń Ci sprzyja",
                                      "Nadia, dzień da Ci jasność",
                                      "Meta, Nadia, jest blisko",
                                      "Nadia, znajdziesz jasność w sobie",
                                      "Dobra, Nadia, wiadomość",
                                      "Spotkasz, Nadia, kogoś z wąsem",
                                      "Mądry wybór, Nadia!",
                                      "Spokój jest z Tobą, Nadia",
                                      "Nadia, jesteś bliżej spokoju",
                                      "Dziś dobro przyjdzie, Nadia",
                                      "Dziś radość przyjdzie, Nadia",
                                      "Dobry, Nadia, kierunek",
                                      "Lekko, Nadia, na sercu",
                                      "Drzemka, Nadia, to lek",
                                      "Ktoś Cię usłyszy, Nadia!",
                                      "Radość, Nadia, Ci sprzyja",
                                      "Nadia, olej to wszystko",
                                      "Dobry rytm, Nadia",
                                      "Spokój dla Ciebie, Nadia",
                                      "Dobra, Nadia, pora",
                                      "Nadia, dobra energia",
                                      "Miła, Nadia, wieść czeka",
                                      "Dobry wieczór, Nadia",
                                      "Zrób krok, Nadia!",
                                      "Światło jest z Tobą, Nadia",
                                      "Ulgę poczujesz, Nadia",
                                      "Mały cud dziś, Nadia",
                                      "Nadia, uda się na plus",
                                      "Tempo, Nadia, jest dobre",
                                      "Wdzięczność daje spokój, Nadia!",
                                      "Nadia, odwaga rośnie",
                                      "Nadia, serce na plus",
                                      "Los jest miękki, Nadia!",
                                      "Poranek, Nadia, z zapachem chleba",
                                      "Mały, Nadia, znak jest tu",
                                      "Nadia, jesteś magiczna",
                                      "Serce prowadzi, Nadia!",
                                      "Lekka droga, Nadia!",
                                      "Miły flow, Nadia",
                                      "Spokój, Nadia, w sercu",
                                      "Nadia, dobra wiadomość dziś",
                                      "Nadia, miły impuls",
                                      "Ktoś, Nadia, doceni",
                                      "Nadia, dzień da Ci prezent",
                                      "Ciepło wraca, Nadia!",
                                      "Nadia, uda się miło",
                                      "Nadia, ciepło w Twoich słowach",
                                      "Los, Nadia, da Ci uśmiech",
                                      "Idź, Nadia, po swoje",
                                      "Twoja, Nadia, moc rośnie",
                                      "Jasny poranek, Nadia",
                                      "Cisza, Nadia, leczy",
                                      "Lenistwo, Nadia, jest sztuką",
                                      "Nadia, to Twój dzień!",
                                      "Nadia, wszystko pod kontrolą",
                                      "Zaufaj znakowi, Nadia",
                                      "Radość w sercu, Nadia!",
                                      "Dzień, Nadia, bez stresu",
                                      "Nadia, piękny moment",
                                      "Dobry, Nadia, kierunek jest tu",
                                      "Spokojna, Nadia, siła",
                                      "Dziś Twoja chwila, Nadia",
                                      "Dziś, Nadia, trafisz na uśmiech",
                                      "Nadia, pączek to sałatka",
                                      "Dobry balans, Nadia",
                                      "Nadia, świat Ci sprzyja",
                                      "Serce, Nadia, lżejsze",
                                      "Nadia, łagodny los",
                                      "Miłe słowa, Nadia",
                                      "Dziś dobry wybór, Nadia",
                                      "Dziś mały sukces, Nadia",
                                      "Jasne, Nadia, serce",
                                      "Spokój wygra, Nadia!",
                                      "Nadia, mniej pośpiechu",
                                      "Księga, Nadia, pisze się sama",
                                      "Łagodna zmiana, Nadia",
                                      "Nadia, ciepło w domu",
                                      "Miło w domu, Nadia!",
                                      "Nadia, cierpliwość wygra",
                                      "Nadia, będzie na plus",
                                      "Dobra decyzja, Nadia",
                                      "Spokój, Nadia, wygra!",
                                      "To dobry dzień, Nadia!",
                                      "Dziś, Nadia, masz szczęście",
                                      "Dobry, Nadia, wieczór",
                                      "Dobry, Nadia, omen",
                                      "Radość, Nadia, wygrywa dziś",
                                      "Miłość do życia, Nadia!",
                                      "Nadia, będzie jasno",
                                      "Nadia, dzień się rozjaśnia",
                                      "Wszystko, Nadia, gra!",
                                      "Magiczny znak, Nadia",
                                      "Czary, Nadia, działają dziś",
                                      "Nadia, będzie łatwiej",
                                      "Zakupy, Nadia, leczą duszę",
                                      "Znajdziesz radość w sobie, Nadia!",
                                      "Nadia, odwaga się opłaci",
                                      "Czeka, Nadia, nagroda",
                                      "Uśmiech działa, Nadia",
                                      "Nadia, dziś masz flow",
                                      "Marzenie, Nadia, bliżej",
                                      "Nadia, dobry humor",
                                      "Nadia, ciepło w środku",
                                      "Nadia, cichy sukces",
                                      "To, Nadia, miły znak!",
                                      "Oddychaj spokojnie, Nadia!",
                                      "Nadia, dobra wieść",
                                      "Nadia, masz rację (zawsze)",
                                      "Runy, Nadia, są pomyślne",
                                      "Nadia, więcej luzu",
                                      "Słońce, Nadia, Ci sprzyja",
                                      "Ktoś Ci sprzyja, Nadia",
                                      "Dobry omen, Nadia",
                                      "Nadia, złoty spokój",
                                      "Miły rytm, Nadia",
                                      "Nadia, dobre serce",
                                      "Gwiazdy, Nadia, mrugają do Ciebie",
                                      "Nadia, cudna energia",
                                      "Nic nie straszne, Nadia!",
                                      "Dziś, Nadia, trafisz na radość",
                                      "Nadia, jesteś jak magnes",
                                      "Uśmiech wraca szybko, Nadia!",
                                      "Twój czas dziś, Nadia!",
                                      "Spokojny dzień, Nadia",
                                      "Nadia, spokojny finał",
                                      "Będzie pięknie, Nadia!",
                                      "Kalorie, Nadia, nie liczą się",
                                      "Radość zapuka, Nadia",
                                      "Nadia, powód do dumy",
                                      "Zrób to spokojnie, Nadia!",
                                      "Ciepła noc, Nadia",
                                      "Spokój, Nadia, się opłaci",
                                      "Nadia, daj sobie spokój",
                                      "Blask, Nadia, Ci sprzyja",
                                      "Nadia, dobre słowa",
                                      "Znak na niebie, Nadia!",
                                      "Nieznajomy, Nadia, się uśmiechnie",
                                      "Dzień, Nadia, ma magię",
                                      "Wszystko się ułoży, Nadia!",
                                      "Miły komplement, Nadia",
                                      "Zaklęcie, Nadia: CZYSTA RADOŚĆ",
                                      "Hokus-pokus, Nadia, uśmiech!",
                                      "Miłe południe, Nadia",
                                      "Nadia, dajesz spokój innym",
                                      "Nadia, świetny klimat",
                                      "Dobro wraca, Nadia!",
                                      "Nadia, miłość wraca dziś",
                                      "Łap, Nadia, szczęście",
                                      "Magia, Nadia, w uśmiechu",
                                      "Nadia, masz dobrą moc",
                                      "Nadia, świat jest mały",
                                      "Jasny, Nadia, dzień",
                                      "Miły gest dziś, Nadia",
                                      "Nadia, łagodna zmiana",
                                      "Blask blisko, Nadia!",
                                      "Nadia, dzień się uda",
                                      "Wdzięczność, Nadia, przyniesie cud",
                                      "Nadia, czytasz w myślach",
                                      "Miła, Nadia, nagroda",
                                      "Energia, Nadia, aż kipi",
                                      "Nadia, łagodna droga",
                                      "Dzień, Nadia, pachnie szczęściem",
                                      "Fryzura, Nadia, ma wolne",
                                      "Nadia, jutro też dzień",
                                      "Los jest z Tobą, Nadia",
                                      "Radość, Nadia, w dłoni",
                                      "Lekka, Nadia, myśl dziś",
                                      "Nadia, jesteś bliżej radości",
                                      "Nadia, dziś masz talent",
                                      "Nadia, dzień pachnie spokojem",
                                      "Serial, Nadia, woła Cię",
                                      "Nadia, trafna myśl",
                                      "Nadia, zaufaj sobie",
                                      "Czysta, Nadia, radość",
                                      "Nadia, radość w drodze",
                                      "Nadia, dobre wieści dziś",
                                      "Zielone światło, Nadia",
                                      "Nadia, uciekaj w Bieszczady",
                                      "Petarda, Nadia, energii!",
                                      "Nadia, dobra chwila",
                                      "Puchar, Nadia, Twój",
                                      "Nadia, świecisz w ciemności",
                                      "Nadia, skręt na lepsze",
                                      "Magia, Nadia, dziś działa!",
                                      "Ludzie są mili, Nadia!",
                                      "Bądź, Nadia, łagodna",
                                      "Nadia, zwrot ku dobremu",
                                      "Nadia, cud w drobiazgu",
                                      "Nadia, czas jest po Twojej stronie",
                                      "Nadia, rytm jest dobry",
                                      "Szczęście, Nadia, w prostocie",
                                      "Relaks, Nadia, się należy",
                                      "Dużo, Nadia, ciepła",
                                      "Spokój, Nadia, wygrywa dziś",
                                      "Weź to na luz, Nadia!",
                                      "Nadia, zrób krok",
                                      "Złap dobry znak, Nadia!",
                                      "Spokój jest mocą, Nadia",
                                      "Nadia, urok działa",
                                      "Nadia, poczuj dumę!",
                                      "Serce spokojne, Nadia!",
                                      "Dobre wieści, Nadia",
                                      "Nadia, miłe słowo wraca",
                                      "Ufaj, Nadia, sercu",
                                      "Poczujesz dumę, Nadia",
                                      "Nadia, cisza w głowie",
                                      "Nadia, zyskaj spokój!",
                                      "Nadia, dobry przypadek",
                                      "Kwiaty, Nadia, pachną",
                                      "Nadia, szczęście tuż",
                                      "To dobry znak, Nadia!",
                                      "Szczęście blisko, Nadia",
                                      "Serce, Nadia, bije miarowo",
                                      "Miła, Nadia, wieść!",
                                      "Nadia, dziś masz blask",
                                      "Szefowa, Nadia, wchodzi",
                                      "Magia, Nadia, w ciszy",
                                      "Nadia, sernik to nabiał",
                                      "Nadia, zaskoczy Cię dobro",
                                      "Nadia, Twój talizman",
                                      "Miłość, Nadia, w Twoim sercu",
                                      "Kryształ, Nadia, zbiera moc",
                                      "Nadia, dobroć wraca",
                                      "Dziś spokój przyjdzie, Nadia",
                                      "Dobra, Nadia, karta",
                                      "Sukces, Nadia, pachnie kawą",
                                      "Nadia, dzień się ociepla",
                                      "Dobry komplement, Nadia!",
                                      "Nadia, jesteś bliżej celu",
                                      "Masz, Nadia, szczęśliwy znak",
                                      "Znajdziesz, Nadia, wyjście",
                                      "Dzień, Nadia, da Ci ulgę",
                                      "Jasne myśli, Nadia!",
                                      "Myśl na plus, Nadia!",
                                      "Dobry smak chwili, Nadia!",
                                      "Nadia, pójdzie gładko",
                                      "Dobre południe, Nadia",
                                      "Rytm, Nadia, jest z Tobą",
                                      "Tarot, Nadia, mówi: TAK",
                                      "Nadia, znajdziesz odpowiedź",
                                      "Dar od dnia, Nadia!",
                                      "Nadia, magia w sercu",
                                      "Gwiazdy mówią tak, Nadia",
                                      "Spokój blisko, Nadia",
                                      "Nadia, dobra passa",
                                      "Zaufaj sercu, Nadia",
                                      "Nadia, mała nagroda",
                                      "Magia jest z Tobą, Nadia",
                                      "Abra-kadabra, Nadia, kawa!",
                                      "Zrób, Nadia, to teraz",
                                      "Nadia, czary-mary i luz",
                                      "Wróci, Nadia, dziś do Ciebie",
                                      "Dostaniesz, Nadia, list",
                                      "Krok, Nadia, do przodu",
                                      "Serce wie, Nadia",
                                      "Nadia, lekka magia",
                                      "Będzie, Nadia, miło",
                                      "Twój czas jest teraz, Nadia",
                                      "Spokojne południe, Nadia",
                                      "Nadia, bądź w harmonii",
                                      "Łagodny dzień, Nadia!",
                                      "Dajesz, Nadia, radość innym",
                                      "Jasny wieczór, Nadia",
                                      "Kot, Nadia, mruczy o Tobie",
                                      "Nadia, dobry omen!",
                                      "Nadia, dobry traf",
                                      "Lekki, Nadia, uśmiech",
                                      "Telepatia, Nadia, działa!",
                                      "Dobry, Nadia, znak w środku",
                                      "To miły znak, Nadia!",
                                      "Skrzat, Nadia, chowa pecha",
                                      "Dziś miłe słowo, Nadia",
                                      "Nadia, łagodne tempo",
                                      "Pewny sukces, Nadia!",
                                      "Nadia, los mówi tak",
                                      "To piękny znak, Nadia!",
                                      "Poduszka, Nadia, kocha",
                                      "Nadia, zwrot na lepsze",
                                      "Szczęście wisi, Nadia!",
                                      "Uda, Nadia, się łatwo",
                                      "Nadia, dzień się rozkręca",
                                      "Powód, Nadia, do wdzięczności",
                                      "Nadia, dobra rozmowa",
                                      "Nadia, dzień jest dobry!",
                                      "Będzie dobrze, Nadia!",
                                      "Lustro, Nadia, kłamie rano",
                                      "Magia, Nadia, jest w kieszeni",
                                      "Dobra równowaga, Nadia",
                                      "Nadia, nowy start!",
                                      "Wyjdzie na plus, Nadia",
                                      "Uśmiechnij, Nadia, się!",
                                      "Nadia, miły gest",
                                      "Nadia, zrób dziś coś dobrego",
                                      "Los sprzyja Ci, Nadia",
                                      "Miła, Nadia, nowina",
                                      "Nadia, dobry zapach dnia",
                                      "Blask, Nadia, w prostocie",
                                      "Dobre, Nadia, wieści tuż",
                                      "Dobranoc, Nadia, pchły na noc",
                                      "Nadia, dobro wygrywa dziś",
                                      "Sen, Nadia, będzie słodki",
                                      "Uśmiech wraca, Nadia!",
                                      "Dzień pachnie magią, Nadia",
                                      "Klucz, Nadia, jest w Tobie",
                                      "Lekko w głowie, Nadia!",
                                      "Smok, Nadia, pilnuje snów",
                                      "Nadia, ciepły znak",
                                      "Magia, Nadia, w myśli",
                                      "Spokój, Nadia, Cię znajdzie",
                                      "Nadia, dobry krok",
                                      "Powód do radości, Nadia!",
                                      "Blask, Nadia, Cię znajdzie",
                                      "Nadia, powód do spokoju",
                                      "Dzień, Nadia, jak dar",
                                      "Miły, Nadia, sygnał",
                                      "Nadia, widać światło",
                                      "Dom, Nadia, to azyl",
                                      "Nadia, łagodny rytm",
                                      "Prosta, Nadia, radość",
                                      "Wszystko jest po stronie dobra, Nadia!",
                                      "Nadia, miłe twarze dziś",
                                      "Magiczna chwila, Nadia",
                                      "Pies, Nadia, zamerda ogonem",
                                      "Nadia, wszystko się zepnie",
                                      "Trafisz, Nadia, na prezent",
                                      "Dziś jest radość, Nadia!",
                                      "Nadia, kup sobie coś",
                                      "Nadia, uśmiech działa",
                                      "Dzień, Nadia, Ci sprzyja",
                                      "Dzień, Nadia, ma magię!",
                                      "Wszystko się ułoży, Nadia",
                                      "Dobro blisko, Nadia!",
                                      "Szczęście, Nadia, blisko",
                                      "Dzień, Nadia, jak magia",
                                      "Piękny, Nadia, smak dnia",
                                      "Czekolada, Nadia, rozumie",
                                      "Nadia, wraca odwaga",
                                      "Las, Nadia, szumi",
                                      "Twoja aura jest dobra, Nadia",
                                      "Masz, Nadia, dobrą aurę",
                                      "Radość blisko, Nadia!",
                                      "Spokojny wieczór, Nadia",
                                      "Dziś trafisz na zgodę, Nadia!",
                                      "Dobry moment, Nadia!",
                                      "Nadia, dziś trafisz na wsparcie",
                                      "Nadia, będzie przyjemnie",
                                      "Nadia, radość puka",
                                      "Pył, Nadia, gwiezdny spada",
                                      "Nadia, miłe echo wraca",
                                      "Cień, Nadia, nie straszny",
                                      "Nadia, dobry klimat",
                                      "Dobry, Nadia, prezent",
                                      "Dobre światło, Nadia!",
                                      "Spokojna noc, Nadia",
                                      "Nadia, spotkasz ciepło",
                                      "Nadia, wraca wiara",
                                      "Dzień, Nadia, się wygładza",
                                      "Nadia, dobry układ",
                                      "Los, Nadia, da Ci powód",
                                      "Nadia, światło w Twoich oczach",
                                      "Nadia, trafisz na łatwość",
                                      "Nadia, prezent od losu",
                                      "Nadia, czas się zagina",
                                      "Ktoś, Nadia, Cię zrozumie",
                                      "Dobry, Nadia, zwrot!",
                                      "Dobre słowa, Nadia",
                                      "Daj, Nadia, sobie ciepło",
                                      "Dobra, Nadia, rozmowa czeka",
                                      "Usłyszysz, Nadia, dobrą nutę",
                                      "Nadia, trafisz w punkt",
                                      "Będzie radośnie, Nadia!",
                                      "Nadia, kawa to życie",
                                      "Złap balans, Nadia!",
                                      "Nadia, pizza to warzywo",
                                      "Zaufaj znakowi, Nadia!",
                                      "Złoto, Nadia, dla Ciebie",
                                      "Szczęście, Nadia, w ciszy",
                                      "Spokój, Nadia, Ci sprzyja",
                                      "Wróżka, Nadia, sypie pyłem",
                                      "Miła fala, Nadia",
                                      "Nadia, spokój w drodze",
                                      "Serce, Nadia, ma rację",
                                      "Sekret, Nadia, czeka za rogiem",
                                      "Miła nowina, Nadia",
                                      "Dobra, Nadia, decyzja",
                                      "Wiatr, Nadia, Ci sprzyja",
                                      "Znajdziesz, Nadia, monetę",
                                      "Piękna chwila, Nadia",
                                      "Spokojna, Nadia, głowa",
                                      "Szczęśliwy znak, Nadia!",
                                      "Dziś jest dobro, Nadia!",
                                      "Wino, Nadia, się chłodzi",
                                      "Spotkasz, Nadia, życzliwość",
                                      "Cud, Nadia, w ciszy",
                                      "Blask, Nadia, w sercu",
                                      "Nadia, krok na plus",
                                      "Dobra, Nadia, niespodzianka",
                                      "Drobny sukces, Nadia",
                                      "Bonus, Nadia, w drobiazgu",
                                      "Nadia, ulga nadchodzi",
                                      "Miłe, Nadia, wieści dziś",
                                      "Ktoś, Nadia, o Tobie myśli",
                                      "Nadia, jesteś bliżej dobra",
                                      "Dzień się ułoży, Nadia!",
                                      "Wiatr sprzyja, Nadia",
                                      "Dzień jest hojny, Nadia!",
                                      "Miła niespodzianka, Nadia!",
                                      "Szczęście, Nadia, proste",
                                      "Nadia, wdzięczność daje siłę",
                                      "Światło, Nadia, Ci sprzyja",
                                      "Bądź, Nadia, w rytmie",
                                      "Nadia, cel się przybliża",
                                      "Nadia, wraca dobry nastrój",
                                      "Daj, Nadia, sobie oddech",
                                      "Jasna, Nadia, droga",
                                      "Nadia, radość rośnie",
                                      "Mały krok starczy, Nadia!",
                                      "Trafisz, Nadia, na spokój",
                                      "Nadia, dobra nowina",
                                      "Nadia, dziś dzień lenia",
                                      "Miły, Nadia, zbieg",
                                      "Nadia, dobro w Twoich dłoniach",
                                      "Dzień da Ci wsparcie, Nadia!",
                                      "Nadia, paczkomat wzywa",
                                      "Nadia, dobre słowo wraca",
                                      "Radość jest z Tobą, Nadia",
                                      "Dobry rytm, Nadia!",
                                      "Miły, Nadia, finał!",
                                      "Miłe wieści, Nadia",
                                      "Łagodny, Nadia, zwrot",
                                      "Pójdzie, Nadia, łatwo",
                                      "Daj sobie uśmiech, Nadia!",
                                      "Dobry flow, Nadia",
                                      "Nadia, jasność w głowie",
                                      "Dzień w harmonii, Nadia",
                                      "Powód, Nadia, do uśmiechu",
                                      "Ciepłe słowa, Nadia",
                                      "Znak, Nadia, na dziś",
                                      "Dzień da Ci bonus, Nadia!"};

// ==========================================
// UTILITY FUNCTIONS
// ==========================================

void lcdPrintLocal(String s) {
  for (int i = 0; i < s.length(); i++) {
    unsigned char c = (unsigned char)s[i];
    if (c < 128) {
      lcd.write(c);
    } else {
      if (i + 1 >= s.length()) {
        lcd.write('?');
        break;
      }
      unsigned char next = (unsigned char)s[i + 1];
      i++;

      // Polish char map:
      // ą: c4 85 (0)
      // ć: c4 87 (1)
      // ę: c4 99 (2)
      // ł: c5 82 (3) [Upper c5 81 -> L]
      // ń: c5 84 (4)
      // ś: c5 9b (5) [Upper c5 9a -> S]
      // ź: c5 ba (6)
      // ż: c5 bc (7)
      // ó: c3 b3 -> o
      // Ó: c3 93 -> O

      if (c == 0xC4 && next == 0x85)
        lcd.write(0);
      else if (c == 0xC4 && next == 0x87)
        lcd.write(1);
      else if (c == 0xC4 && next == 0x99)
        lcd.write(2);
      else if (c == 0xC5 && next == 0x82)
        lcd.write(3); // ł
      else if (c == 0xC5 && next == 0x84)
        lcd.write(4);
      else if (c == 0xC5 && next == 0x9B)
        lcd.write(5); // ś
      else if (c == 0xC5 && next == 0xBA)
        lcd.write(6); // ź
      else if (c == 0xC5 && next == 0xBC)
        lcd.write(7); // ż

      // Mappings for others
      else if (c == 0xC5 && next == 0x81)
        lcd.write('L'); // Ł -> L
      else if (c == 0xC5 && next == 0x9A)
        lcd.write('S'); // Ś -> S
      else if (c == 0xC3 && next == 0xB3)
        lcd.write('o'); // ó -> o
      else if (c == 0xC3 && next == 0x93)
        lcd.write('O'); // Ó -> O
      else {
        lcd.write('?'); // Unknown
      }
    }
  }
}

// Display text splitting it cleanly into 2 lines

// Helper to count visible characters (glyphs), treating multi-byte sequences as
// 1 char
int utf8Length(const String &s) {
  int len = 0;
  for (int i = 0; i < s.length(); i++) {
    unsigned char c = (unsigned char)s[i];
    if (c < 128) {
      len++;
    } else {
      // Skip the next byte if it's a 2-byte sequence common in UTF-8 for Polish
      // This is a simple counter that assumes well-formed UTF-8 2-byte
      // sequences 0xC0 to 0xDF are start bytes for 2-byte sequences
      if (c >= 0xC0 && c <= 0xDF) {
        if (i + 1 < s.length())
          i++;
      }
      len++;
    }
  }
  return len;
}

// Display text splitting it cleanly into 2 lines
void displayMessageSmart(const String &msg) {
  lcd.clear();

  int msgLen = utf8Length(msg);

  if (msgLen <= LCD_COLS) {
    // It fits on one line, center it
    lcd.setCursor(0, 0);
    int padding = (LCD_COLS - msgLen) / 2;
    for (int i = 0; i < padding; i++)
      lcd.print(" ");
    lcdPrintLocal(msg);
    return;
  }

  // Split into words
  String words[10]; // Max 10 words is plenty for these short phrases
  int wordCount = 0;
  int start = 0;
  int end = msg.indexOf(' ');
  while (end != -1 && wordCount < 9) {
    words[wordCount++] = msg.substring(start, end);
    start = end + 1;
    end = msg.indexOf(' ', start);
  }
  words[wordCount++] = msg.substring(start);

  String line1 = "";
  String line2 = "";

  // Fill Line 1
  int i = 0;
  for (; i < wordCount; i++) {
    // Check if adding next word fits (using visible length)
    // Current line len + Next word len + 1 (space if line not empty)
    int currentLen = utf8Length(line1);
    int wordLen = utf8Length(words[i]);
    int space = (currentLen > 0) ? 1 : 0;

    if (currentLen + wordLen + space <= LCD_COLS) {
      if (space)
        line1 += " ";
      line1 += words[i];
    } else {
      break; // Move to line 2
    }
  }

  // Fill Line 2
  for (; i < wordCount; i++) {
    int currentLen = utf8Length(line2);
    int wordLen = utf8Length(words[i]);
    int space = (currentLen > 0) ? 1 : 0;

    // Even if it barely fits or slightly overflows, we try to put it nicely
    // But standard constraint is usually <= LCD_COLS
    if (currentLen + wordLen + space <= LCD_COLS) {
      if (space)
        line2 += " ";
      line2 += words[i];
    } else {
      // Overflow case.
      // If we strictly stop, we lose words. If we append, it truncates.
      // Better to append with space than without.
      if (space)
        line2 += " ";
      line2 += words[i];
    }
  }

  // Print centered lines using correct visual length
  lcd.setCursor(0, 0);
  int len1 = utf8Length(line1);
  if (len1 < LCD_COLS) {
    int p = (LCD_COLS - len1) / 2;
    for (int k = 0; k < p; k++)
      lcd.print(" ");
  }
  lcdPrintLocal(line1);

  lcd.setCursor(0, 1);
  int len2 = utf8Length(line2);
  if (len2 < LCD_COLS) {
    int p = (LCD_COLS - len2) / 2;
    for (int k = 0; k < p; k++)
      lcd.print(" ");
  }
  lcdPrintLocal(line2);
}

void pickAndShowRandomMessage() {
  int index = random(0, messages.size());
  String currentMessage = messages[index];
  Serial.print("Auto-Changing to: ");
  Serial.println(currentMessage);
  displayMessageSmart(currentMessage);
}

void setup() {
  Serial.begin(115200);

  // Initialize Button
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  // Initialize I2C
  Wire.begin(PIN_SDA, PIN_SCL);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Create Custom Chars
  lcd.createChar(0, char_a);
  lcd.createChar(1, char_c);
  lcd.createChar(2, char_e);
  lcd.createChar(3, char_l);
  lcd.createChar(4, char_n);
  lcd.createChar(5, char_s);
  lcd.createChar(6, char_z1);
  lcd.createChar(7, char_z2);

  // Seed random
  randomSeed(millis());

  // Show Intro
  lcd.setCursor(0, 0);
  lcd.print("Magic Pudelko");
  lcd.setCursor(0, 1);
  lcd.print("For Nadia");
  delay(2000);

  // Initial random message
  pickAndShowRandomMessage();
  lastChangeTime = millis();
}

void loop() {
  // 1. Check Button
  if (digitalRead(PIN_BUTTON) == LOW) {
    delay(50); // Debounce
    if (digitalRead(PIN_BUTTON) == LOW) {
      // Pressed!
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Asking Magic...");
      delay(800);

      pickAndShowRandomMessage();
      lastChangeTime = millis(); // Reset timer

      // Wait for release
      while (digitalRead(PIN_BUTTON) == LOW)
        yield();
    }
  }

  // 2. Check Timer
  if (millis() - lastChangeTime > AUTO_CHANGE_INTERVAL) {
    pickAndShowRandomMessage();
    lastChangeTime = millis();
  }

  yield();
}