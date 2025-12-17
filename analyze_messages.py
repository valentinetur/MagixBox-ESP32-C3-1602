
import re

def analyze_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    # Extract the messages vector content
    # Look for "const std::vector<String> messages = {" ... "};"
    match = re.search(r'const std::vector<String> messages = \{(.*?)\};', content, re.DOTALL)
    
    if not match:
        print("Error: Could not find messages vector in file.")
        return

    messages_block = match.group(1)
    
    # Split by comma, strip quotes and whitespace
    # We need to be careful about not splitting commas inside quotes, although here it seems simple "...", "..."
    # A simple regex to find strings inside quotes is better
    
    message_list = re.findall(r'"(.*?)"', messages_block)
    
    total_phrases = len(message_list)
    unique_phrases = set(message_list)
    duplicates = total_phrases - len(unique_phrases)
    
    duplicate_list = []
    seen = set()
    for msg in message_list:
        if msg in seen:
            duplicate_list.append(msg)
        else:
            seen.add(msg)
            
    nadia_start = 0
    nadia_middle = 0
    nadia_end = 0
    
    for msg in message_list:
        # Normalize a bit for checking position
        trimmed = msg.strip()
        
        # Check start
        if trimmed.startswith("Nadia"):
            nadia_start += 1
        # Check end (ignoring punctuation like ! or . if present at very end, though user strings seem clean)
        # Actually, let's look for "Nadia" at the very end of the string content
        elif trimmed.endswith("Nadia") or trimmed.endswith("Nadia!"):
            nadia_end += 1
        # Check middle
        elif "Nadia" in trimmed:
            nadia_middle += 1
            
    print(f"Total phrases: {total_phrases}")
    print(f"Duplicates found: {duplicates}")
    if duplicates > 0:
        print(f"Duplicate phrases: {set(duplicate_list)}")
        
    print(f"Phrases starting with 'Nadia': {nadia_start}")
    print(f"Phrases with 'Nadia' in the middle: {nadia_middle}")
    print(f"Phrases with 'Nadia' at the end: {nadia_end}")

if __name__ == "__main__":
    analyze_file('/Users/mac/Documents/PlatformIO/Projects/ESP8266 MGIXBOX/src/main.cpp')
