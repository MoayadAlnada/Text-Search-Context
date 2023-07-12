import os
import time

def search_in_files(search_word, folder_path):
    # Get the list of text files in the specified folder
    files = [file for file in os.listdir(folder_path) if file.endswith('.txt')]

    # Open the result file for writing
    with open('results.txt', 'w', encoding='utf-8') as result:
        # Iterate through each file
        start_time = time.time()
        for file_name in files:
            file_path = os.path.join(folder_path, file_name)

            # Open the file for reading
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as file:
                lines = file.readlines()


            # Search for the word in each line
            for i, line in enumerate(lines):
                if search_word in line:
                    # Copy the word line and 2 lines below it
                    result.write(f"{file_name}:{i+1}:\n")
                    result.write(line)
                    result.write(lines[i+1])
                    result.write(lines[i])
                    result.write('\n')  # Add a line break between results

    print("Search complete. Results have been saved to results.txt in", time.time() - start_time, "seconds")


# Specify the folder path and search word
folder_path = 'textfiles'
search_word = 'word'

# Execute the search
search_in_files(search_word, folder_path)
