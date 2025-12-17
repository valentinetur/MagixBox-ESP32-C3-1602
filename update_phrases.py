
import re
import random

# Existing new phrases from the previous step (I will read them from the file or just include them here to serve the user's request of "all-all-all")
# Actually, the user wants me to generate MORE for two specific sections, AND insert EVERYTHING (old + new + newer) into main.cpp.

# 1. Read existing main.cpp to get current phrases
def get_existing_phrases(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()
    match = re.search(r'const std::vector<String> messages = \{(.*?)\};', content, re.DOTALL)
    if not match: return []
    raw = re.findall(r'"(.*?)"', match.group(1))
    return raw

# 2. Define the NEW phrases (including the ones I just generated in text file + NEW EXTRA ones requested)
new_phrases_list = [
    # --- FROM PREVIOUS STEP (100) ---
    # MAGIE
    "Gwiazdy, Nadia, mrugają do Ciebie", "Kosmos, Nadia, Cię przytula", "Księżyc, Nadia, zna Twój sekret",
    "Magia, Nadia, jest w kieszeni", "Wróżka, Nadia, sypie pyłem", "Pył, Nadia, gwiezdny spada",
    "Sekret, Nadia, czeka za rogiem", "Czary, Nadia, działają dziś", "Zaklęcie, Nadia, na uśmiech",
    "Różdżka, Nadia, gotowa", "Hokus-pokus, Nadia, uśmiech!", "Abra-kadabra, Nadia, kawa!",
    "Wszechświat, Nadia, notuje", "Planeta, Nadia, sprzyja", "Kometa, Nadia, szczęścia",
    "Aura, Nadia, świeci na fioletowo", "Twój, Nadia, anioł czuwa", "Skrzat, Nadia, chowa pecha",
    "Smok, Nadia, pilnuje snów", "Eliksir, Nadia, radości",
    
    # HUMOR
    "Nadia, zjedz ciastko!", "Ciastko, Nadia, nie tuczy dziś", "Nadia, kawa to życie",
    "Kawa, Nadia, naprawi wszystko", "Czekolada, Nadia, rozumie", "Nadia, dziś dzień lenia",
    "Lenistwo, Nadia, jest sztuką", "Nadia, korona Ci spadła", "Królowa, Nadia, idzie na tron",
    "Nadia, rządzisz tym dniem", "Nadia, olej to wszystko", "Miej, Nadia, to gdzieś",
    "Nadia, foch jest okej", "Nadia, bądź dzikim kotem", "Kot, Nadia, mruczy o Tobie",
    "Nadia, dziś tylko Netflix", "Serial, Nadia, woła Cię", "Nadia, kocyk już czeka",
    "Wino, Nadia, się chłodzi", "Nadia, bąbelki w głowie", "Jednorożec, Nadia, już biegnie",
    "Nadia, jesteś boska!", "Lustro, Nadia, kłamie rano", "Fryzura, Nadia, ma wolne",
    "Dziś, Nadia, bez diety", "Kalorie, Nadia, nie liczą się", "Zrób, Nadia, głupią minę",
    "Śmiech, Nadia, to zdrowie", "Nadia, kup sobie coś", "Zakupy, Nadia, leczą duszę",
    
    # ENERGY
    "Petarda, Nadia, energii!", "Ogień, Nadia, w Tobie!", "Nadia, rozbij ten bank",
    "Nadia, świat jest mały", "Nadia, niemożliwe nie istnieje", "Pokaż, Nadia, im wszystkim",
    "Szefowa, Nadia, wchodzi", "Nadia, masz tę moc!", "Siła, Nadia, jest kobietą",
    "Energia, Nadia, aż kipi", "Iskry, Nadia, lecą!", "Burza, Nadia, mózgów",
    "Pomysł, Nadia, na milion", "Zrób, Nadia, to teraz", "Odwagi, Nadia, lwico!",
    "Sukces, Nadia, pachnie kawą", "Wygrywasz, Nadia, w cuglach", "Złoto, Nadia, dla Ciebie",
    "Puchar, Nadia, Twój", "Medal, Nadia, za uśmiech",
    
    # COZY
    "Herbata, Nadia, i kocyk", "Ciepłe, Nadia, skarpety", "Deszcz, Nadia, gra melodię",
    "Słońce, Nadia, głaszcze", "Wiatr, Nadia, czesze włosy", "Ptaki, Nadia, śpiewają Ci",
    "Kwiaty, Nadia, pachną", "Las, Nadia, szumi", "Spokój, Nadia, jak w SPA",
    "Relaks, Nadia, się należy", "Drzemka, Nadia, to lek", "Poduszka, Nadia, kocha",
    "Sen, Nadia, będzie słodki", "Dobranoc, Nadia, pchły na noc", "Poranek, Nadia, z zapachem chleba",
    "Dom, Nadia, to azyl", "Serce, Nadia, bije miarowo", "Oddech, Nadia, głęboki",
    "Cisza, Nadia, leczy", "Harmonia, Nadia, w duszy",
    
    # LUCK
    "Spotkasz, Nadia, kogoś z wąsem", "Znajdziesz, Nadia, monetę", "Zobaczysz, Nadia, tęczę",
    "Usłyszysz, Nadia, dobrą nutę", "Zjesz, Nadia, coś pysznego", "Dostaniesz, Nadia, list",
    "Ktoś, Nadia, o Tobie myśli", "Nieznajomy, Nadia, się uśmiechnie", "Pies, Nadia, zamerda ogonem",
    "Kot, Nadia, przebiegnie drogę",

    # --- BRAND NEW EXTRA REQUESTED (MAGIC & HUMOR) ---
    # EXTRA MAGIC
    "Kula, Nadia, widzi sukces", "Tarot, Nadia, mówi: TAK", "Runy, Nadia, są pomyślne",
    "Czarownica, Nadia, to Ty!", "Miotła, Nadia, odpala silnik", "Magia, Nadia, jest w oczach",
    "Zaklęcie, Nadia: CZYSTA RADOŚĆ", "Amulet, Nadia, działa mocno", "Chowańce, Nadia, się cieszą",
    "Księga, Nadia, pisze się sama", "Nadia, świecisz w ciemności", "Kryształ, Nadia, zbiera moc",
    "Nadia, masz szósty zmysł", "Telepatia, Nadia, działa!", "Nadia, czytasz w myślach",
    "Nadia, czas się zagina", "Nadia, podróż w czasie?", "Nadia, lewitujesz nad problemami",
    "Nadia, jesteś magiczna", "Nadia, czary-mary i luz",
    
    # EXTRA HUMOR
    "Nadia, pizza to warzywo", "Nadia, prosecco to owoc", "Nadia, wino to witaminy",
    "Nadia, pączek to sałatka", "Nadia, sernik to nabiał", "Nadia, dieta od jutra",
    "Nadia, jutro też dzień", "Nadia, budzik kłamie", "Nadia, jeszcze 5 minut",
    "Nadia, kto rano wstaje...", "...ten, Nadia, jest niewyspany", "Nadia, praca nie zając",
    "Nadia, uciekaj w Bieszczady", "Nadia, rzuć to wszystko", "Nadia, idź na zakupy",
    "Nadia, karta kredytowa płacze", "Nadia, kurier już jedzie", "Nadia, paczkomat wzywa",
    "Nadia, jesteś jak magnes", "Nadia, przyciągasz kłopoty?", "Nie, Nadia, przyciągasz cuda!",
    "Nadia, masz rację (zawsze)", "Nadia, nie dyskutuj z debilem", "Nadia, uśmiechaj się i machaj",
    "Nadia, udawaj, że wiesz", "Nadia, fake it till you make it", "Nadia, królowa dramatu?",
    "Nie, Nadia, królowa życia!", "Nadia, korona nie uciska?", "Nadia, szpilki są wygodne (kłamstwo)"
]

def capitalize_first(s):
    if not s: return s
    return s[0].upper() + s[1:]

def merge_and_update(filepath):
    # 1. Get Old
    old_phrases = get_existing_phrases(filepath)
    print(f"Old phrases count: {len(old_phrases)}")
    
    # 2. Merge
    # Use a set to avoid duplicates between old code and new text list
    # Normalize strings (strip whitespace)
    combined_set = set()
    for p in old_phrases:
        combined_set.add(p.strip())
    
    for p in new_phrases_list:
        combined_set.add(p.strip())
        
    final_list = list(combined_set)
    print(f"Total merged unique phrases: {len(final_list)}")
    
    # 3. Rebalance Logic (Simplified from previous step)
    # We want roughly equal Name positions to make it dynamic.
    # Current list likely has a mix.
    # Let's categorize efficiently.
    
    starts_with = []
    ends_with = []
    middle = []
    others = []
    
    for msg in final_list:
        if msg.startswith("Nadia, "):
            starts_with.append(msg)
        elif msg.endswith(", Nadia") or msg.endswith(", Nadia!"):
            ends_with.append(msg)
        elif ", Nadia," in msg or ", Nadia " in msg or " Nadia," in msg or " Nadia " in msg:
             # loose check for middle
             middle.append(msg)
        else:
             others.append(msg)
             
    # Since we added a lot of "Nadia, ..." in the new list, we probably have a surplus of Starts-With again.
    # Let's shift some Starts-With to End or Middle if possible.
    
    random.shuffle(starts_with)
    target_len = len(final_list) // 3
    
    # simple heuristic: shift until buckets are roughly even
    while len(starts_with) > target_len + 20: # buffer
        msg = starts_with.pop()
        # "Nadia, rest"
        if not msg.startswith("Nadia, "): 
            others.append(msg)
            continue
            
        rest = msg[7:]
        words = rest.split(' ')
        
        # Try move to end
        if len(ends_with) < target_len:
            # "Rest, Nadia"
            cap_rest = capitalize_first(rest)
            if cap_rest.endswith('.') or cap_rest.endswith('!'):
                 cap_rest = cap_rest[:-1]
            new_msg = f"{cap_rest}, Nadia!"
            ends_with.append(new_msg)
        # Try move to middle
        elif len(middle) < target_len and len(words) >= 2:
            w1 = capitalize_first(words[0])
            r = " ".join(words[1:])
            new_msg = f"{w1}, Nadia, {r}"
            middle.append(new_msg)
        else:
             # Fallback: keep it start or move to end anyway to balance start
             cap_rest = capitalize_first(rest)
             if cap_rest.endswith('.') or cap_rest.endswith('!'):
                 cap_rest = cap_rest[:-1]
             new_msg = f"{cap_rest}, Nadia!"
             ends_with.append(new_msg)
             
    balanced_list = starts_with + ends_with + middle + others
    random.shuffle(balanced_list)
    
    print(f"Final Counts -> Start: {len(starts_with)}, End: {len(ends_with)}, Middle: {len(middle)}, Other: {len(others)}")

    # 4. Generate C++
    cpp_vector = 'const std::vector<String> messages = {\n'
    for i, msg in enumerate(balanced_list):
        # Escape quotes if any (though unlikely here)
        clean_msg = msg.replace('"', '\\"')
        cpp_vector += f'    "{clean_msg}"'
        if i < len(balanced_list) - 1:
            cpp_vector += ',\n'
        else:
            cpp_vector += '\n'
    cpp_vector += '};'
    
    # 5. Write File
    with open(filepath, 'r', encoding='utf-8') as f:
        full_content = f.read()
    
    # Replace vector block
    new_content = re.sub(r'const std::vector<String> messages = \{(.*?)\};', cpp_vector, full_content, flags=re.DOTALL)
    
    with open(filepath, 'w', encoding='utf-8') as f:
        f.write(new_content)

if __name__ == "__main__":
    merge_and_update('/Users/mac/Documents/PlatformIO/Projects/ESP8266 MGIXBOX/src/main.cpp')
