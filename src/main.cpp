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
const std::vector<String> messages = {"Krok, Nadia, da efekt",
                                      "Nadia, magia w kroku",
                                      "Trafisz, Nadia, na jasność",
                                      "Nadia, piękna chwila!",
                                      "Nadia, los jest po Twojej stronie",
                                      "Dobra, Nadia, rozmowa czeka",
                                      "Dobra, Nadia, wiadomość",
                                      "Powód do radości, Nadia!",
                                      "Dobro, Nadia, wraca szybko",
                                      "Los sprzyja, Nadia",
                                      "Miła aura, Nadia",
                                      "Nadia, świat jest po Twojej stronie",
                                      "Ciepły, Nadia, wiatr",
                                      "Nadia, oddech i luz",
                                      "Złap swój rytm, Nadia!",
                                      "Dobra aura, Nadia",
                                      "Nadia, skręt na lepsze",
                                      "Miłe, Nadia, spotkanie",
                                      "Nadia, ciepło w domu",
                                      "Los, Nadia, Cię nagrodzi",
                                      "Nadia, lekki krok",
                                      "Dobra noc, Nadia",
                                      "Spokojny dzień, Nadia",
                                      "Znajdziesz radość w sobie, Nadia!",
                                      "Nadia, zrób dziś coś dobrego",
                                      "Poczujesz dumę, Nadia",
                                      "Spokojna, Nadia, siła",
                                      "Dziś będzie lekko, Nadia",
                                      "Nadia, miła szansa dziś",
                                      "Dobre południe, Nadia",
                                      "W, Nadia, sercu blask",
                                      "Nadia, bądź w harmonii",
                                      "Miło w domu, Nadia!",
                                      "Ulgę poczujesz, Nadia",
                                      "Nadia, będzie Ci miło!",
                                      "Magia, Nadia, w uśmiechu",
                                      "Plan, Nadia, się domknie",
                                      "Nadia, powód do spokoju",
                                      "Dobry smak chwili, Nadia!",
                                      "Nadia, prezent od losu",
                                      "Miły znak, Nadia!",
                                      "Dziś dobry omen, Nadia",
                                      "Mały krok starczy, Nadia!",
                                      "Nadia, dobra rozmowa",
                                      "Nadia, dobre słowa",
                                      "Dzień, Nadia, się klei",
                                      "Nadia, masz szczęśliwy dzień",
                                      "Miła, Nadia, nagroda",
                                      "To będzie dobry dzień, Nadia",
                                      "Nadia, dzień w harmonii",
                                      "Łagodny dzień, Nadia!",
                                      "Nadia, miły gest",
                                      "Zaskoczy, Nadia, Cię los",
                                      "Spokój, Nadia, Cię znajdzie",
                                      "Nadia, uśmiech to klucz",
                                      "Los, Nadia, da Ci powód",
                                      "Nadia, znajdziesz odpowiedź",
                                      "Wszystko, Nadia, gra!",
                                      "Nadia, wraca lekkość",
                                      "Radość wygra, Nadia!",
                                      "Wróci, Nadia, szybko do Ciebie",
                                      "Radość, Nadia, w prostocie",
                                      "Radość, Nadia, w dłoni",
                                      "Jasny, Nadia, plan",
                                      "Twój, Nadia, spokój rośnie",
                                      "Dziś będzie miło, Nadia",
                                      "Nadia, to Twój dzień!",
                                      "Cud, Nadia, w detalu",
                                      "To miły dzień, Nadia!",
                                      "Miły wieczór, Nadia",
                                      "Nadia, odwaga się opłaci",
                                      "Miła energia, Nadia",
                                      "Dobra energia, Nadia",
                                      "Nadia, jesteś bliżej dobra",
                                      "Dziś miła nagroda, Nadia",
                                      "Dziś, Nadia, bądź lekka",
                                      "Nadia, wdzięk dnia",
                                      "Nadia, piękny moment",
                                      "Nadia, mała nagroda",
                                      "Dobra, Nadia, zmiana idzie",
                                      "Nadia, znajdziesz jasność w sobie",
                                      "Ciepły wieczór, Nadia",
                                      "Łagodny dzień, Nadia",
                                      "Znajdziesz, Nadia, wyjście",
                                      "Miłe, Nadia, zdanie dziś",
                                      "Nadia, znajdziesz prostą drogę",
                                      "Nadia, miłe spojrzenie",
                                      "Dobre, Nadia, słowo czeka",
                                      "Złap równowagę, Nadia!",
                                      "Miły, Nadia, sygnał",
                                      "Spokojna, Nadia, głowa",
                                      "Serce, Nadia, ma rację",
                                      "Nadia, intuicja jest ostra",
                                      "Przeczucie, Nadia, jest dobre",
                                      "Nadia, dobra energia",
                                      "Miły, Nadia, moment",
                                      "Cud, Nadia, w rozmowie",
                                      "Nadia, szczęście Cię znajdzie",
                                      "Widać, Nadia, zielone światło",
                                      "Magia w drobiazgu, Nadia",
                                      "Miły balans, Nadia",
                                      "Zaufaj sobie, Nadia!",
                                      "Nadia, dobro Cię znajdzie",
                                      "Jasny, Nadia, dzień",
                                      "Dobry zwrot dziś, Nadia",
                                      "Dobry, Nadia, sygnał",
                                      "Nadia, los da Ci szansę",
                                      "Miła nowina, Nadia",
                                      "Cud, Nadia, w uśmiechu",
                                      "Nadia, miłe słowo wraca",
                                      "Nadia, będzie lekko",
                                      "Jasny wieczór, Nadia",
                                      "Myśl na plus, Nadia!",
                                      "Miła chwila, Nadia",
                                      "Serce ma rację, Nadia",
                                      "Nadia, więcej spokoju",
                                      "Dobre, Nadia, zaskoczenie",
                                      "Nadia, wraca odwaga",
                                      "Nadia, dobra iskra",
                                      "Dziś, Nadia, się uda",
                                      "Dobry, Nadia, zwrot",
                                      "Spokój, Nadia, jest mocą",
                                      "Dobra, Nadia, aura",
                                      "Urok dziś działa, Nadia!",
                                      "Nadia, zaufaj sobie",
                                      "Magia, Nadia, w myśli",
                                      "Nadia, zrób dziś coś małego",
                                      "Krok, Nadia, do przodu",
                                      "Radość w sercu, Nadia!",
                                      "Miły rytm, Nadia",
                                      "Poczuj, Nadia, dumę",
                                      "Dobry poranek, Nadia",
                                      "Nadia, mały sukces",
                                      "Dobry komplement, Nadia!",
                                      "Nadia, dobra godzina",
                                      "Urok, Nadia, w Twoim głosie",
                                      "To, Nadia, dobry dzień!",
                                      "Spokojna noc, Nadia",
                                      "Urok działa dziś, Nadia",
                                      "Sprawy, Nadia, się ułożą",
                                      "Dobry, Nadia, kierunek jest tu",
                                      "Nadia, dobroć wraca",
                                      "Nadia, dziś trafisz na wsparcie",
                                      "Serce, Nadia, lżejsze",
                                      "Dzień, Nadia, ma magię!",
                                      "Szczęście jest tu, Nadia!",
                                      "Wszystko się ułoży, Nadia!",
                                      "Nadia, znak dla Ciebie",
                                      "Dziś miłe słowo, Nadia",
                                      "Nadia, dzień pachnie spokojem",
                                      "Nadia, dobra wiadomość dziś",
                                      "Wiatr, Nadia, Ci sprzyja",
                                      "Czeka, Nadia, nagroda",
                                      "Nadia, los Cię lubi dziś",
                                      "Dar, Nadia, od losu",
                                      "Dzień, Nadia, jest łagodny",
                                      "Weź to na luz, Nadia!",
                                      "Światło, Nadia, Ci sprzyja",
                                      "Nadia, miękki spokój",
                                      "Jesteś we właściwym miejscu, Nadia!",
                                      "Lekko, Nadia, na sercu",
                                      "Jasny, Nadia, sygnał",
                                      "Dzień, Nadia, da Ci radość",
                                      "Gwiazdy mówią tak, Nadia",
                                      "Łagodna zmiana, Nadia",
                                      "Dobry, Nadia, obrót",
                                      "Radość blisko, Nadia!",
                                      "Znak, Nadia, na dziś",
                                      "Nadia, jesteś bliżej radości",
                                      "Dziś dobry splot, Nadia",
                                      "Nadia, dobry wiatr",
                                      "Nadia, drzwi otwarte",
                                      "Nic nie straszne, Nadia!",
                                      "Nadia, znak jest dobry",
                                      "Lekka droga, Nadia!",
                                      "Wszystko się ułoży, Nadia!",
                                      "Nadia, proste szczęście",
                                      "Nadia, nie spiesz się",
                                      "Nadia, dobra myśl",
                                      "Nadia, Twoja cierpliwość wygra",
                                      "Dzień, Nadia, jest miły",
                                      "Zaufaj znakowi, Nadia!",
                                      "Magia, Nadia, dziś działa!",
                                      "Piękny znak, Nadia",
                                      "Nadia, uda się pięknie",
                                      "Szczęście wisi, Nadia!",
                                      "Omen, Nadia, jest jasny",
                                      "Dziś spokój przyjdzie, Nadia",
                                      "Nadia, spokój wygra",
                                      "Nadia, spotkasz uśmiech",
                                      "Drzwi się otwierają, Nadia",
                                      "Dziś, Nadia, trafisz na uśmiech",
                                      "Nadia, krok na plus",
                                      "Nadia, łagodny los",
                                      "Przeczucie się sprawdzi, Nadia!",
                                      "Nadia, trafisz na łatwość",
                                      "Nadia, jesteś bliżej marzeń",
                                      "Szczęście wygrywa dziś, Nadia!",
                                      "Mały cud dziś, Nadia",
                                      "Ktoś, Nadia, Cię doceni",
                                      "Nadia, zyskaj spokój!",
                                      "Nadia, serce na plus",
                                      "Masz, Nadia, dobrą aurę",
                                      "Dobre światło, Nadia!",
                                      "Daj, Nadia, sobie ciepło",
                                      "Nadia, czas jest po Twojej stronie",
                                      "Nadia, jesteś na dobrej drodze",
                                      "Nadia, wraca radość",
                                      "Dziś miły gest, Nadia",
                                      "Miły dzień, Nadia",
                                      "Blask, Nadia, w środku",
                                      "Łagodny, Nadia, zwrot",
                                      "Drzwi, Nadia, otwarte!",
                                      "Dziś szczęście przyjdzie, Nadia",
                                      "Nadia, dziś Twój dzień",
                                      "Miłość Ci sprzyja, Nadia!",
                                      "Nadia, jasny uśmiech",
                                      "Magia, Nadia, w dłoni",
                                      "Blask, Nadia, Cię znajdzie",
                                      "Nadia, wszystko się zepnie",
                                      "Nadia, omen na plus",
                                      "Intuicja wie, Nadia",
                                      "Dobry, Nadia, impuls",
                                      "Radość blisko, Nadia!",
                                      "Miła, Nadia, chwila",
                                      "Nadia, dajesz dobre znaki",
                                      "Nadia, ktoś pomoże",
                                      "Pójdzie, Nadia, łatwo",
                                      "Dobry znak, Nadia",
                                      "To piękny znak, Nadia!",
                                      "Spotkasz, Nadia, życzliwość",
                                      "Miłe spotkanie, Nadia",
                                      "Życzliwość, Nadia, wraca",
                                      "Mały, Nadia, znak jest tu",
                                      "Bez, Nadia, obaw dziś",
                                      "Radość wraca, Nadia!",
                                      "Zmiana na plus, Nadia!",
                                      "Złap, Nadia, oddech",
                                      "Nadia, wdzięczność daje siłę",
                                      "Wszystko, Nadia, na plus",
                                      "Gwiazdy sprzyjają, Nadia",
                                      "Ktoś Ci sprzyja, Nadia",
                                      "Zaufaj sercu, Nadia",
                                      "Dzień, Nadia, pachnie dobrze",
                                      "Wiatr sprzyja, Nadia",
                                      "Dziś Twój czas, Nadia",
                                      "Bonus, Nadia, w drobiazgu",
                                      "Nadia, wróci to do Ciebie",
                                      "Dzień da Ci wsparcie, Nadia!",
                                      "Magiczna chwila, Nadia",
                                      "Wróci, Nadia, w dobrym stylu",
                                      "Intuicja jest trafna, Nadia!",
                                      "Powód, Nadia, do wdzięczności",
                                      "Nadia, los da Ci spokój",
                                      "Magia jest z Tobą, Nadia",
                                      "Nadia, dzień Cię nagrodzi",
                                      "Piękny, Nadia, smak dnia",
                                      "Spokój, Nadia, w sercu",
                                      "Wygra, Nadia, spokój",
                                      "Drobny sukces, Nadia",
                                      "Nadia, wdzięczność daje radość",
                                      "Wszystko się uda, Nadia!",
                                      "Spokój, Nadia, wraca dziś",
                                      "Uśmiech jest z Tobą, Nadia",
                                      "Oddychaj lekko, Nadia!",
                                      "Nadia, dobry krok",
                                      "Szczęście blisko, Nadia!",
                                      "Nadia, dziś masz flow",
                                      "Nadia, jesteś bliżej spokoju",
                                      "Prosta, Nadia, wygrana",
                                      "Nadia, spokojny finał",
                                      "Nadia, dzień jest piękny",
                                      "Nadia, cudny moment",
                                      "Nadia, zrób dziś coś dla siebie",
                                      "Dobro, Nadia, wraca dziś",
                                      "Nadia, miły impuls",
                                      "Wszystko, Nadia, ma tempo",
                                      "Nadia, dajesz ciepłą energię",
                                      "Dobry, Nadia, smak dnia",
                                      "Nadia, miłość wraca dziś",
                                      "Nadia, czujesz dobry kierunek",
                                      "Miłe, Nadia, wieści dziś",
                                      "Dobra, Nadia, niespodzianka",
                                      "Serce wie, Nadia",
                                      "Nadia, dobra nitka losu",
                                      "Miła, Nadia, nowina",
                                      "Ciepłe słowa dziś, Nadia!",
                                      "Radość rośnie, Nadia",
                                      "Blask, Nadia, w sercu",
                                      "Piękny dzień, Nadia",
                                      "Nadia, łagodny los!",
                                      "Blask blisko, Nadia",
                                      "Uśmiechnij, Nadia, się!",
                                      "Więcej, Nadia, radości",
                                      "Moc, Nadia, w Tobie",
                                      "Nadia, trafisz w punkt",
                                      "Nadia, miły gest!",
                                      "To miły znak, Nadia!",
                                      "Nadia, trafisz na szansę",
                                      "Nadia, widać światło",
                                      "Drobny, Nadia, sukces",
                                      "Nadia, dobra nowina",
                                      "Uśmiech wraca, Nadia!",
                                      "Jesteś, Nadia, bliżej światła",
                                      "Nadia, dziś trafisz na znak",
                                      "Dobry flow, Nadia",
                                      "Blask, Nadia, Ci sprzyja",
                                      "Los, Nadia, da Ci bonus",
                                      "Ktoś, Nadia, poda rękę",
                                      "Dobro blisko, Nadia!",
                                      "Będzie, Nadia, wsparcie",
                                      "Nadia, dziś bądź sobą",
                                      "Spokój blisko, Nadia",
                                      "Będzie spokojnie, Nadia!",
                                      "Trafisz, Nadia, na spokój",
                                      "Trafisz, Nadia, na radość",
                                      "Wszystko, Nadia, pasuje",
                                      "Nadia, dobry przypadek",
                                      "Nadia, dziś masz wdzięk",
                                      "Nadia, dobrze to czujesz",
                                      "Złap dobry moment, Nadia!",
                                      "Nadia, daj sobie spokój",
                                      "Jasna noc, Nadia",
                                      "Dobra harmonia, Nadia",
                                      "Miłe południe, Nadia",
                                      "Dobry, Nadia, balans",
                                      "To będzie miłe, Nadia",
                                      "Idź, Nadia, po swoje",
                                      "Nadia, magia w sercu",
                                      "Ludzie są mili, Nadia!",
                                      "Jasny dzień, Nadia",
                                      "To dobry dzień, Nadia!",
                                      "Nadia, zaufaj znakowi",
                                      "Masz, Nadia, szczęśliwy znak",
                                      "Blask wraca, Nadia!",
                                      "Nadia, nowy start!",
                                      "Dziś trafisz na prostotę, Nadia!",
                                      "Nadia, dzień się układa",
                                      "Dziś jest światło, Nadia!",
                                      "Dobra wróżba, Nadia",
                                      "Zielone światło, Nadia",
                                      "Spokój, Nadia, wygrywa dziś",
                                      "Nadia, dobry zapach dnia",
                                      "Nadia, pójdzie gładko",
                                      "Lekki, Nadia, uśmiech",
                                      "Nadia, dobra iskra w oczach",
                                      "Nadia, dobro wygrywa dziś",
                                      "Miła równowaga, Nadia",
                                      "Niespodzianka, Nadia, na plus",
                                      "Nadia, więcej ciepła",
                                      "Nadia, miła wiadomość",
                                      "Los sprzyja Ci, Nadia",
                                      "To, Nadia, miły znak!",
                                      "Nadia, będzie łatwiej",
                                      "Dzień, Nadia, bez stresu",
                                      "Nadia, miłe twarze dziś",
                                      "Miła fala, Nadia",
                                      "Nadia, jesteś bliżej celu",
                                      "Nadia, radość rośnie",
                                      "Nadia, dzień się ociepla",
                                      "Dzień, Nadia, jak magia",
                                      "Równowaga wraca, Nadia!",
                                      "Wdzięczność daje spokój, Nadia!",
                                      "Jesteś w dobrym miejscu, Nadia!",
                                      "Nadia, będzie jasno",
                                      "Nadia, więcej luzu",
                                      "Spokój, Nadia, się opłaci",
                                      "Nadia, dobra rada",
                                      "Dobry, Nadia, znak w środku",
                                      "Nadia, wraca dobry nastrój",
                                      "Będzie, Nadia, miło",
                                      "Dobry rytm, Nadia!",
                                      "Miła niespodzianka, Nadia!",
                                      "Nadia, piękny znak",
                                      "Nadia, dzień na plus",
                                      "Czysta, Nadia, radość",
                                      "Nadia, przyjaźń Ci sprzyja",
                                      "Daj, Nadia, sobie oddech",
                                      "Nadia, trafisz na dobro",
                                      "Nadia, trafna myśl",
                                      "Magia, Nadia, w domu",
                                      "Dobra, Nadia, wieść czeka",
                                      "Blask, Nadia, w prostocie",
                                      "Dziś blask przyjdzie, Nadia",
                                      "Cień, Nadia, nie straszny",
                                      "Nadia, dobre słowo wraca",
                                      "Wygrasz, Nadia, czas",
                                      "Jasny plan dziś, Nadia",
                                      "Czas, Nadia, jest łaskawy",
                                      "Ktoś, Nadia, Cię zrozumie",
                                      "Nadia, wszystko się uda",
                                      "Zaufaj sobie, Nadia",
                                      "Miłość, Nadia, w Twoim sercu",
                                      "Dobry, Nadia, ukłon losu",
                                      "Dobry, Nadia, omen",
                                      "Spokój dla Ciebie, Nadia",
                                      "Dziś, Nadia, trafisz na ciepło",
                                      "Dziś Twoja chwila, Nadia",
                                      "Nadia, bądź w świetle",
                                      "Jasne, Nadia, spojrzenie",
                                      "Wdzięczność, Nadia, przyniesie cud",
                                      "Nadia, poczuj dumę!",
                                      "Wszystko gra, Nadia!",
                                      "Nadia, cel się przybliża",
                                      "Dobry, Nadia, znak tu",
                                      "Dzień, Nadia, się wygładza",
                                      "Znajdziesz, Nadia, sens",
                                      "Znak, Nadia, jest czytelny",
                                      "Dziś jest spokój, Nadia!",
                                      "Nadia, dziś masz spokój",
                                      "Nadia, łagodne tempo",
                                      "Los jest miękki, Nadia!",
                                      "Miły znak, Nadia",
                                      "Nadia, dobry wybór!",
                                      "Dobra, Nadia, passsa",
                                      "Dajesz, Nadia, radość innym",
                                      "Nadia, znajdziesz spokój w sobie",
                                      "Nadia, blask w drodze",
                                      "Zaskoczy, Nadia, Cię uśmiech",
                                      "Nadia, złoty spokój",
                                      "Ciepła energia, Nadia",
                                      "Miłość do życia, Nadia!",
                                      "Zrób to spokojnie, Nadia!",
                                      "Nadia, dobry znak dziś",
                                      "Dziś mały sukces, Nadia",
                                      "Jasna, Nadia, droga",
                                      "Dobry, Nadia, dzień",
                                      "Magia, Nadia, jest tu",
                                      "Nadia, mniej pośpiechu",
                                      "Nadia, zwrot na lepsze",
                                      "Spotkasz, Nadia, dobro",
                                      "Dobry, Nadia, prezent",
                                      "Miły znak dla Nadii",
                                      "Nadia, dzień da Ci jasność",
                                      "Nadia, dobra siła",
                                      "Nadia, miłość wygrywa dziś",
                                      "Nadia, rytm jest dobry",
                                      "Wszystko na plus, Nadia!",
                                      "Złap równowagę, Nadia!",
                                      "Dzień, Nadia, jak dar",
                                      "Dobre, Nadia, zdanie dziś",
                                      "Dziś będzie lżej, Nadia",
                                      "Czas, Nadia, na plus",
                                      "Dzień, Nadia, da Ci ulgę",
                                      "Nadia, będzie po Twojemu",
                                      "Nadia, dobry klimat",
                                      "Dzień, Nadia, jest przychylny",
                                      "Dziś jest dobro, Nadia!",
                                      "Nadia, wszystko pod kontrolą",
                                      "Nadia, miła wiadomość dziś",
                                      "Nadia, omen jest łagodny",
                                      "Miły finał, Nadia",
                                      "Miły gest, Nadia",
                                      "Twoja wiara rośnie, Nadia!",
                                      "Daj sobie uśmiech, Nadia!",
                                      "Nadia, trafisz na okazję",
                                      "Spokój blisko, Nadia!",
                                      "Bądź, Nadia, odważna",
                                      "Miły komplement, Nadia",
                                      "Lekki, Nadia, dzień",
                                      "Dobre światło, Nadia",
                                      "Dobra nowina, Nadia",
                                      "Twój czas jest teraz, Nadia",
                                      "Szczęście mruga, Nadia",
                                      "Szczęście, Nadia, proste",
                                      "Miły, Nadia, komplement",
                                      "Dziś, Nadia, trafisz na radość",
                                      "Nadia, będzie klarownie",
                                      "Nadia, ciepły znak",
                                      "Dziś, Nadia, masz siłę",
                                      "Nadia, pewny krok",
                                      "Miła harmonia, Nadia",
                                      "Dobre, Nadia, zakończenie",
                                      "Zaufaj sercu, Nadia!",
                                      "Dobry, Nadia, wieczór",
                                      "Dobry dzień, Nadia",
                                      "Zyskaj, Nadia, spokój",
                                      "Dobry, Nadia, wybór",
                                      "Nadia, świat Ci sprzyja",
                                      "Dobra, Nadia, fala",
                                      "Nadia, ulga nadchodzi",
                                      "Nadia, dziś masz blask",
                                      "Serce spokojne, Nadia!",
                                      "Nadia, czysta myśl dziś",
                                      "Prosta, Nadia, magia",
                                      "Szczęście, Nadia, w drodze",
                                      "Szczęście, Nadia, w dłoni",
                                      "Serce prowadzi, Nadia!",
                                      "Piękny, Nadia, uśmiech",
                                      "Prosto, Nadia, do celu",
                                      "Nadia, dobro wraca",
                                      "Światło sprzyja, Nadia",
                                      "Miłe, Nadia, słowa",
                                      "Spokój jest mocą, Nadia",
                                      "Miłe słowa, Nadia",
                                      "Mądry wybór, Nadia!",
                                      "Nadia, równe tempo",
                                      "Radość jest tu, Nadia",
                                      "Nadia, świetny klimat",
                                      "Nadia, dobre słowa dziś",
                                      "Nadia, pójdzie po Twojemu",
                                      "Dobra rozmowa dziś, Nadia!",
                                      "Spokój jest z Tobą, Nadia",
                                      "Nadia, serce wie",
                                      "Trafisz, Nadia, na prezent",
                                      "Dzień da Ci bonus, Nadia!",
                                      "Dziś dobry znak, Nadia",
                                      "Nadia, wraca spokój",
                                      "Będzie lekko, Nadia!",
                                      "Nadia, balans jest Twój",
                                      "Miła, Nadia, wieść!",
                                      "Nadia, dobry układ",
                                      "Dziś trafisz na spokój, Nadia!",
                                      "Nadia, świat Ci sprzyja dziś",
                                      "Nadia, miły finał dziś",
                                      "Dobra, Nadia, zmiana już tu",
                                      "Szczęście, Nadia, w prostocie",
                                      "Dobra równowaga, Nadia",
                                      "Nadia, odwaga rośnie",
                                      "Nadia, lekka magia",
                                      "Dobre słowa, Nadia",
                                      "Dobra, Nadia, decyzja",
                                      "Świetny nastrój, Nadia!",
                                      "Spokojny wieczór, Nadia",
                                      "Nadia, urok działa",
                                      "Cud, Nadia, w ciszy",
                                      "Nadia, nowy start",
                                      "Nadia, powód do dumy",
                                      "Nadia, łagodny rytm",
                                      "Nadia, dobre wieści dziś",
                                      "Bądź, Nadia, w rytmie",
                                      "Nadia, krok da ulgę",
                                      "Spokój, Nadia, wygra!",
                                      "Nadia, miły poranek",
                                      "Nadia, dobre spojrzenie",
                                      "Nadia, dobra wieść",
                                      "Dobry wiatr, Nadia",
                                      "Twoja aura jest dobra, Nadia",
                                      "Dobro wraca, Nadia!",
                                      "Wyjdzie na plus, Nadia",
                                      "Cel, Nadia, jest realny",
                                      "Dom, Nadia, Ci sprzyja",
                                      "Złoty moment, Nadia!",
                                      "Nadia, spotkasz wsparcie",
                                      "Szczęście blisko, Nadia",
                                      "Nadia, los mówi tak",
                                      "Nadia, znajdziesz miły skrót",
                                      "Wzrośnie, Nadia, nadzieja",
                                      "Dobry rytm, Nadia",
                                      "Nadia, coś się ułoży",
                                      "Nadia, Twoja łagodność wygra",
                                      "Nadia, plan się uda",
                                      "Nadia, złap szczęście",
                                      "Złap balans, Nadia!",
                                      "Radość zapuka, Nadia",
                                      "Nadia, uśmiech działa",
                                      "Nadia, dajesz dobre światło",
                                      "Spokój rośnie, Nadia!",
                                      "Dobry, Nadia, wiatr!",
                                      "Nadia, Twoja radość rośnie",
                                      "Nadia, magia w oczach",
                                      "Dzień, Nadia, Ci sprzyja",
                                      "Wszystko się ułoży, Nadia",
                                      "Blask wraca dziś, Nadia!",
                                      "Dzień jest Twój, Nadia!",
                                      "Dobra fala, Nadia",
                                      "Trafny, Nadia, ruch",
                                      "Nadia, serce wie!",
                                      "Trafisz, Nadia, dobrze",
                                      "Daj, Nadia, sobie czas",
                                      "Dobre wieści, Nadia",
                                      "Pomyślność, Nadia, dziś",
                                      "Nadia, dobra wróżba",
                                      "Nadia, będzie na plus",
                                      "Będzie pięknie, Nadia!",
                                      "Flow, Nadia, jest z Tobą",
                                      "Dobry, Nadia, zwrot!",
                                      "Nadia, ciepło w środku",
                                      "Dobry omen, Nadia",
                                      "Nadia, dobry humor",
                                      "Magiczny dzień, Nadia",
                                      "Nadia, cichy sukces",
                                      "Dobro wraca, Nadia",
                                      "Nadia, dzień się uda",
                                      "Nadia, dobry plan",
                                      "Dobra decyzja, Nadia",
                                      "Twój czas dziś, Nadia!",
                                      "Ciepłe południe, Nadia",
                                      "Radość, Nadia, tu!",
                                      "Nadia, ciepłe słowa",
                                      "Nadia, cisza w głowie",
                                      "Nadia, dzień pachnie magią",
                                      "Marzenie, Nadia, bliżej",
                                      "Nadia, szczęście mruga",
                                      "Dziś będzie jasno, Nadia",
                                      "Nadia, mały cud dziś",
                                      "Dobra, Nadia, aura!",
                                      "Dobry, Nadia, znak wciąż",
                                      "Nadia, dziś masz talent",
                                      "Spokój, Nadia, w duszy",
                                      "Będzie jasno, Nadia!",
                                      "Złap dobry znak, Nadia!",
                                      "Wróci, Nadia, w miłej formie",
                                      "Klucz, Nadia, jest w Tobie",
                                      "Los, Nadia, sprzyja",
                                      "To dobry znak, Nadia!",
                                      "Idź łagodnie, Nadia!",
                                      "Dzień się ułoży, Nadia!",
                                      "Miły, Nadia, smak dnia",
                                      "Magia, Nadia, w ciszy",
                                      "Zaufaj, Nadia, sobie!",
                                      "Miło, Nadia, się złoży",
                                      "Dobry wieczór, Nadia",
                                      "Dzień, Nadia, bez pośpiechu",
                                      "Uda, Nadia, się łatwo",
                                      "Nadia, zaskoczy Cię dobro",
                                      "Dobro blisko, Nadia",
                                      "Nadia, miły prezent",
                                      "Nadia, zrób coś miłego",
                                      "Zaufaj znakowi, Nadia",
                                      "Szczęśliwy znak, Nadia!",
                                      "Jasny plan, Nadia!",
                                      "Nadia, dobry splot",
                                      "Trafisz, Nadia, w punkt!",
                                      "Jasne myśli, Nadia!",
                                      "Spokojny finał, Nadia",
                                      "Nadia, Twoje szczęście rośnie",
                                      "Nadia, uda się na plus",
                                      "Nadia, dziś masz luz",
                                      "Dzień jest hojny, Nadia!",
                                      "Nadia, cierpliwość wygra",
                                      "Lekka, Nadia, myśl dziś",
                                      "Ciepła noc, Nadia",
                                      "Radość, Nadia, Ci sprzyja",
                                      "Ciepły poranek, Nadia",
                                      "Dziś trafisz w punkt, Nadia",
                                      "Nadia, dobra chwila",
                                      "Los jest z Tobą, Nadia",
                                      "Nadia, łagodna zmiana",
                                      "Bądź, Nadia, spokojna",
                                      "Ktoś, Nadia, doceni",
                                      "Dziś dobry zwrot, Nadia",
                                      "Lekko w głowie, Nadia!",
                                      "Dzień, Nadia, pachnie szczęściem",
                                      "Piękna, Nadia, chwila",
                                      "Trafny, Nadia, plan",
                                      "Dobrze, Nadia, to widać",
                                      "Wszystko, Nadia, gra",
                                      "Będzie radośnie, Nadia!",
                                      "Nadia, spokój w drodze",
                                      "Zrób krok, Nadia!",
                                      "Ciepło do Ciebie, Nadia",
                                      "Nadia, cudna energia",
                                      "Nadia, radość puka",
                                      "Dziś dobry wybór, Nadia",
                                      "Blask blisko, Nadia!",
                                      "Czas, Nadia, działa dla Ciebie",
                                      "Dzień, Nadia, ma magię",
                                      "To, Nadia, miły dzień!",
                                      "Dobre iskry, Nadia!",
                                      "Powód, Nadia, do uśmiechu",
                                      "Prosta, Nadia, radość",
                                      "Będzie dobrze, Nadia!",
                                      "Dar od dnia, Nadia!",
                                      "Nadia, gwiazdy sprzyjają",
                                      "Uśmiech wraca, Nadia!",
                                      "Intuicja, Nadia, Ci sprzyja",
                                      "Światło jest z Tobą, Nadia",
                                      "Bądź, Nadia, w dobrym tonie",
                                      "Magiczny znak, Nadia",
                                      "Uśmiech działa, Nadia",
                                      "Nadia, Twój talizman",
                                      "Los da Ci znak, Nadia!",
                                      "Miły, Nadia, finał",
                                      "Nadia, dzień jest jasny",
                                      "Dziś wygra spokój, Nadia",
                                      "Blask, Nadia, w Tobie rośnie",
                                      "Dziś trafisz na zgodę, Nadia!",
                                      "Ciepłe, Nadia, serce",
                                      "Miła rozmowa, Nadia",
                                      "Krok, Nadia, da radość",
                                      "Spokój, Nadia, Ci sprzyja",
                                      "Miłe zaskoczenie, Nadia!",
                                      "Jasne południe, Nadia",
                                      "Nadia, jasność w głowie",
                                      "Dobra, Nadia, pomoc",
                                      "Nadia, masz dobrą moc",
                                      "Los, Nadia, da Ci uśmiech",
                                      "Dobry omen dziś, Nadia",
                                      "Nadia, radosny rytm",
                                      "Nadia, ktoś Ci sprzyja",
                                      "Mała, Nadia, radość",
                                      "Twoja, Nadia, moc rośnie",
                                      "Nadia, spokój w prostocie",
                                      "Nadia, światło w Twoich oczach",
                                      "Radość jest z Tobą, Nadia",
                                      "Miłe wieści, Nadia",
                                      "Idzie, Nadia, dobrze",
                                      "Szczęście, Nadia, w ciszy",
                                      "Dzień w harmonii, Nadia",
                                      "Nadia, łagodna droga",
                                      "Miłe, Nadia, chwile",
                                      "Nadia, dobry ton dziś",
                                      "Dzień pachnie magią, Nadia",
                                      "Nadia, zwrot ku dobremu",
                                      "Miły, Nadia, zbieg",
                                      "Dobra, Nadia, pora",
                                      "Dobra, Nadia, karta",
                                      "Nadia, ciepło w Twoich słowach",
                                      "Miła noc, Nadia",
                                      "Nadia, radość w drodze",
                                      "Ktoś Cię usłyszy, Nadia!",
                                      "Nadia, dzień da Ci prezent",
                                      "Bądź, Nadia, łagodna",
                                      "Nadia, szczęście tuż",
                                      "Jasne, Nadia, serce",
                                      "Znak na niebie, Nadia!",
                                      "Nadia, spotkasz ciepło",
                                      "Nadia, miłe echo wraca",
                                      "Dzień, Nadia, Ci sprzyja dziś",
                                      "Radość, Nadia, wygrywa dziś",
                                      "Czysta, Nadia, harmonia",
                                      "Nadia, wraca wiara",
                                      "Nadia, dzień jest dobry",
                                      "Nadia, dziś trafisz na harmonię",
                                      "Nadia, dobre serce",
                                      "Magia, Nadia, w detalu",
                                      "Nadia, dzień jest dobry!",
                                      "Dobry, Nadia, kierunek",
                                      "Nadia, dobre tempo",
                                      "Jasny poranek, Nadia",
                                      "Nadia, ufaj sobie",
                                      "Miła, Nadia, wieść czeka",
                                      "Nadia, trafna rada",
                                      "Pewny sukces, Nadia!",
                                      "Nadia, dajesz spokój innym",
                                      "Nadia, dzień się rozkręca",
                                      "To Twój dzień, Nadia!",
                                      "Ciepłe słowa, Nadia",
                                      "Pojawi, Nadia, się szansa",
                                      "Dziś się uda, Nadia",
                                      "Dziś jest magia, Nadia!",
                                      "Złap oddech, Nadia",
                                      "Nadia, dobra odpowiedź jest tu",
                                      "Dziś jest radość, Nadia!",
                                      "Miły flow, Nadia",
                                      "Nadia, dobra passa",
                                      "Nadia, będzie przyjemnie",
                                      "Nadia, uda się miło",
                                      "Ciepło wraca, Nadia!",
                                      "Nadia, Twoja dobroć wygra",
                                      "To piękny znak, Nadia!",
                                      "Wróci, Nadia, dziś do Ciebie",
                                      "Nadia, dziś trafisz na jasność",
                                      "Radość, Nadia, Cię znajdzie",
                                      "Zielone, Nadia, światło dziś",
                                      "Meta, Nadia, jest blisko",
                                      "Szczęście, Nadia, blisko",
                                      "Radość blisko, Nadia",
                                      "Nadia, dobra kontrola",
                                      "Uśmiech, Nadia, działa",
                                      "Złoty, Nadia, dzień",
                                      "Nadia, jasna myśl",
                                      "Dobry moment, Nadia!",
                                      "Nadia, dobry omen!",
                                      "Dzień, Nadia, się rozjaśni",
                                      "Spokojne południe, Nadia",
                                      "Ufaj, Nadia, sercu",
                                      "Dobro, Nadia, wróci",
                                      "Dziś radość przyjdzie, Nadia",
                                      "Dzień, Nadia, Cię lubi",
                                      "Nadia, miły telefon",
                                      "Uśmiech wraca szybko, Nadia!",
                                      "Uśmiechnij się, Nadia!",
                                      "Będzie miło, Nadia!",
                                      "Nadia, miły klimat",
                                      "Cel jest blisko, Nadia!",
                                      "Nadia, los Ci sprzyja",
                                      "To, Nadia, dobry znak!",
                                      "Tempo, Nadia, jest dobre",
                                      "Dobro, Nadia, wraca!",
                                      "Dziś, Nadia, masz szczęście",
                                      "Serce, Nadia, Ci sprzyja dziś",
                                      "Szczęście tuż-tuż, Nadia",
                                      "Piękna chwila, Nadia",
                                      "Balans, Nadia, wraca",
                                      "Dobry balans, Nadia",
                                      "Jesteś na dobrej drodze, Nadia!",
                                      "Nadia, trafi się okazja",
                                      "Wszystko jest po stronie dobra, Nadia!",
                                      "Miły gest dziś, Nadia",
                                      "Rytm, Nadia, jest z Tobą",
                                      "Dobre, Nadia, wieści tuż",
                                      "Nadia, dzień jest radosny",
                                      "Radość, Nadia, wraca dziś",
                                      "Dobry, Nadia, błysk",
                                      "Ciepło, Nadia, wraca!",
                                      "Oddychaj spokojnie, Nadia!",
                                      "Szczęśliwy znak, Nadia",
                                      "Nadia, dobry traf",
                                      "Nadia, cud w drobiazgu",
                                      "Spokój wygra, Nadia!",
                                      "Wraca jasność, Nadia!",
                                      "Dużo, Nadia, ciepła",
                                      "Dziś mały cud, Nadia",
                                      "Spokojny poranek, Nadia",
                                      "Spokój wraca, Nadia!",
                                      "Nadia, jasność wygrywa dziś",
                                      "Nadia, lekki krok!",
                                      "Słońce, Nadia, Ci sprzyja",
                                      "Nadia, szczęście w kroku",
                                      "Łap, Nadia, szczęście",
                                      "Miły poranek, Nadia",
                                      "Nadia, dobra myśl wraca",
                                      "Nadia, zrób krok",
                                      "Nadia, dzień się rozjaśnia",
                                      "Nadia, dobro w Twoich dłoniach",
                                      "Miły, Nadia, finał!",
                                      "Dziś dobro przyjdzie, Nadia",
                                      "Dziś na plus, Nadia"};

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