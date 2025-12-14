# Project 2: Page Replacement Algorithms
# CSCI 340
# Rahat Moktadir
# 24188226
# This program will implement OPT and LRU page replacement algorithms to compare page faults on specific reference strings

def calculate_opt(pages):
    """
    Implementing the Optimal (OPT) page replacement algorithm
    Replaces the page that will not be used for the longest period of time 

    Args:
        pages (list): A list of integers representing the page reference string

    Returns:
        int: The total number of page faults
    """

    frames = []
    page_faults = 0
    num_frames = 3

    for i in range(len(pages)):
        current_page = pages[i]

        # Checking if the current page is already in frames (HIT)
        if current_page in frames:
            continue

        # If the current page is not in frames (MISS)
        page_faults += 1

        # If there is space in frames, add the current page
        if len(frames) < num_frames:
            frames.append(current_page)
        else:
            # If frames are full, find the page to replace
            # Find the page that won't be used for the longest period of time
            furthest_index = -1
            victim_frame = -1

            for frame in frames:
                try:
                    # Find the next use of the page
                    # Use slicing method to look ahead
                    next_use_index = pages[i + 1:].index(frame)
                except ValueError:
                    # If the page is not found in the future, it is best to replace it
                    victim_frame = frame
                    break

                # Otherwise we keep track of the page with the furthest next use
                if next_use_index > furthest_index:
                    furthest_index = next_use_index
                    victim_frame = frame
            
            # Replace the victim frame with the current page
            frames[frames.index(victim_frame)] = current_page

    return page_faults


def calculate_lru(pages):
    """
    Implementing the Least Recently Used (LRU) page replacement algorithm
    Replaces the page that hasn't been used for the longest amount of time
    
    Args:
        pages (list): A list of integers representing the page reference string
        
    Returns:
        int: The total number of page faults
    """

    frames = []
    page_faults = 0
    num_frames = 3

    for page in pages:
        if page in frames:
            # If it is a HIT, update the usage by moving the page to the end of the list (most recently used)
            frames.remove(page)
            frames.append(page)
        else:
            # If it is a MISS, we have a page fault
            page_faults += 1
            if len(frames) < num_frames:
                frames.append(page)
            else:
                # If frames are full, remove the first page (least recently used) and append new page
                frames.pop(0)
                frames.append(page)

    return page_faults

def main():
    """
    We use the main function to exceute the algorithms on the reference strings and output the results
    """

    reference_strings = [
        [3, 6, 9, 2, 4, 9, 1, 7, 3, 0, 8, 2, 1, 2, 9, 5, 7, 2, 8, 5],
        [0, 6, 3, 1, 2, 6, 3, 5, 2, 4, 1, 3, 5, 6, 1, 4, 2, 2, 5, 7],
        [2, 1, 4, 2, 5, 4, 5, 3, 5, 2, 0, 1, 1, 0, 2, 3, 2, 4, 0, 3]
    ]

    for pages in reference_strings:
        # Convert the list to string format for better output readability
        string_format = ",".join(map(str, pages))

        # Calculate page faults 
        opt_faults = calculate_opt(pages)
        lru_faults = calculate_lru(pages)

        # Print results
        print(f"Page-Reference String: {string_format}")
        print(f"OPT: {opt_faults}")
        print(f"LRU: {lru_faults}")

if __name__ == "__main__":
    main()
    
