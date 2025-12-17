
import re
import random

def capitalize_first(s):
    if not s: return s
    return s[0].upper() + s[1:]

def lowercase_first(s):
    if not s: return s
    return s[0].lower() + s[1:]

def rebalance_file(filepath):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    match = re.search(r'const std::vector<String> messages = \{(.*?)\};', content, re.DOTALL)
    if not match:
        print("Error description: Could not find messages vector.")
        return

    messages_block = match.group(1)
    # Using previous regex to find strings
    raw_message_list = re.findall(r'"(.*?)"', messages_block)
    
    # Remove duplicates first to start clean
    unique_list = sorted(list(set(raw_message_list)))
    
    starts_with_nadia = []
    ends_with_nadia = []
    middle_nadia = []
    others = []

    for msg in unique_list:
        stripped = msg.strip()
        if stripped.startswith("Nadia,"):
            starts_with_nadia.append(stripped)
        elif stripped.endswith(", Nadia") or stripped.endswith(", Nadia!"):
            ends_with_nadia.append(stripped)
        elif ", Nadia," in stripped:
             middle_nadia.append(stripped)
        else:
             others.append(stripped)

    print(f"Initial counts - Start: {len(starts_with_nadia)}, Middle: {len(middle_nadia)}, End: {len(ends_with_nadia)}, Other: {len(others)}")

    total = len(unique_list)
    target = total // 3
    
    # We have way too many "Starts with Nadia" (600+). We need to convert them.
    # We need roughly 'target' (~270) in each bucket.
    # Current 'End' is ~200. Needs ~70 more.
    # Current 'Middle' is ~1. Needs ~270 more.
    
    # Shuffle the source list to randomize which ones get transformed
    random.seed(42) # Deterministic for reproducibility
    random.shuffle(starts_with_nadia)
    
    needed_for_middle = target - len(middle_nadia)
    needed_for_end = target - len(ends_with_nadia)
    
    # Lists to hold transformed phrases
    new_middle = []
    new_end = []
    kept_start = []
    
    for msg in starts_with_nadia:
        # msg format: "Nadia, rest of phrase"
        # Extract "rest of phrase"
        if not msg.startswith("Nadia, "):
            kept_start.append(msg)
            continue
            
        rest = msg[7:] # "Nadia, " is 7 chars
        words = rest.split(' ')
        
        # Decide where to move based on needs and feasibility
        
        # Priority 1: Fill Middle (hardest constraints)
        if len(new_middle) < needed_for_middle and len(words) >= 2:
            # Can convert to middle: "Word1, Nadia, Word2..."
            # Capitalize word1
            w1 = capitalize_first(words[0])
            rest_of_sentence = " ".join(words[1:])
            # Construct: "Word1, Nadia, rest..."
            new_msg = f"{w1}, Nadia, {rest_of_sentence}"
            new_middle.append(new_msg)
            
        # Priority 2: Fill End
        elif len(new_end) < needed_for_end:
            # Convert to end: "Rest..., Nadia"
            # Need to capitalize first letter of Rest?
            # 'rest' is "dobry dzień" -> "Dobry dzień"
            capitalized_rest = capitalize_first(rest)
            # Check if it ends with punctuation
            if capitalized_rest.endswith('.') or capitalized_rest.endswith('!'):
                capitalized_rest = capitalized_rest[:-1]
                
            new_msg = f"{capitalized_rest}, Nadia!"
            new_end.append(new_msg)
            
        else:
            kept_start.append(msg)
            
    # Combine all
    final_list = kept_start + ends_with_nadia + new_end + middle_nadia + new_middle + others
    
    # Re-verify counts
    c_start = len(kept_start)
    c_mid = len(middle_nadia) + len(new_middle)
    c_end = len(ends_with_nadia) + len(new_end)
    
    print(f"New counts - Start: {c_start}, Middle: {c_mid}, End: {c_end}, Other: {len(others)}")
    
    # Shuffle final list so they are mixed in the file
    random.shuffle(final_list)

    # Generate C++ Code
    cpp_vector = 'const std::vector<String> messages = {\n'
    for i, msg in enumerate(final_list):
        cpp_vector += f'    "{msg}"'
        if i < len(final_list) - 1:
            cpp_vector += ',\n'
        else:
            cpp_vector += '\n'
    cpp_vector += '};'

    # Replace in content
    new_content = content.replace(f'const std::vector<String> messages = {{{messages_block}}};', cpp_vector)
    
    with open(filepath, 'w', encoding='utf-8') as f:
        f.write(new_content)

if __name__ == "__main__":
    rebalance_file('/Users/mac/Documents/PlatformIO/Projects/ESP8266 MGIXBOX/src/main.cpp')
