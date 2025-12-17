
import re

def clean_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    match = re.search(r'const std::vector<String> messages = \{(.*?)\};', content, re.DOTALL)
    if not match:
        print("Error: Could not find messages vector.")
        return

    messages_block = match.group(1)
    message_list = re.findall(r'"(.*?)"', messages_block)

    # Dedup preserving order
    seen = set()
    unique_list = []
    
    # helper for checking equality more loosely if needed? No, exact string match is fine.
    for msg in message_list:
        if msg not in seen:
            unique_list.append(msg)
            seen.add(msg)

    # Generate C++ Code
    cpp_vector = 'const std::vector<String> messages = {\n'
    for i, msg in enumerate(unique_list):
        cpp_vector += f'    "{msg}"'
        if i < len(unique_list) - 1:
            cpp_vector += ',\n'
        else:
            cpp_vector += '\n'
    cpp_vector += '};'

    # Replace in content
    new_content = content.replace(f'const std::vector<String> messages = {{{messages_block}}};', cpp_vector)
    
    with open(filepath, 'w', encoding='utf-8') as f:
        f.write(new_content)

    print(f"Cleaned {len(message_list) - len(unique_list)} duplicates.")
    print(f"New total: {len(unique_list)}")
    
    # Recalculate stats on unique list
    nadia_start = 0
    nadia_middle = 0
    nadia_end = 0
    
    for msg in unique_list:
        trimmed = msg.strip()
        if trimmed.startswith("Nadia"):
            nadia_start += 1
        elif trimmed.endswith("Nadia") or trimmed.endswith("Nadia!"):
            nadia_end += 1
        elif "Nadia" in trimmed:
            # Check if it's really a separate word or part of "Nadii"?
            # User phrase list uses "Nadia", "Nadii" (case 187: "Miły znak dla Nadii").
            # User asked "In how many phrases is Nadia in the middle".
            # "Nadia" substring search finds "Nadii" only if we search "Nadi".
            # Strict search for "Nadia"
            nadia_middle += 1
            
    print(f"Stats (Unique):")
    print(f"Total: {len(unique_list)}")
    print(f"Starts with Nadia: {nadia_start}")
    print(f"Nadia in middle: {nadia_middle}")
    print(f"Nadia at end: {nadia_end}")

if __name__ == "__main__":
    clean_file('/Users/mac/Documents/PlatformIO/Projects/ESP8266 MGIXBOX/src/main.cpp')
