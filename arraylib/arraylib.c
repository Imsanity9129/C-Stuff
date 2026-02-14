# include "arraylib.h"
# include <stdio.h>


/*
This is the implementation of the functions in arraylib.h. 
Please read the comments in arraylib.h before you start working on this file.
*/

unsigned int find_all_matches(int arr[], int size, int target, int results[]){
    int freq = 0;   // Keeping track of how many targets are in the array
	for (int i = 0; i < size; i++) // iterating through array
	{
		if (arr[i] == target) // seeing if the current number is the target
			{
				results[freq] = i;  // saving index of target to array
				freq ++;            // incrementing freq since we found a target
			}
	}
    return freq;                    // return freq
}

unsigned int sum_positives(int arr[], int size){
    int total = 0;      // init a total to keep track of sum

    for (int i = 0; i < size; i++){ // iterating through the array
        if (arr[i] > 0){            // if current num is positive
            total += arr[i];        // add to running sum
        }
    }
    return total;                   // return answer
}

bool contains_prime(unsigned int arr[], int size){
    
    for (int i = 0; i < size; i++){                     // iterating through array
        if (arr[i] < 2){                                // if current num is less than 2
            continue;                                   // skip         
        }
        bool prime = true;                              // assume current num is prime
        for (int j = 2; j * j <= arr[i]; j++){          // iterating through numbers less than equal to sqrt of current num
            if (arr[i] % j == 0){                       // if current num is divisible by j
                prime = false;                          // current num is not prime
                break;
            }
        }   
        if (prime) return true;                         // if current num is prime return true
    }
    return false;                                       //  return false if none are prime
}

bool is_reverse_sorted(int arr[], int size){
    for (int i = 1; i < size; i++){                     // iterating through array
        if (arr[i] > arr[i - 1]){                        // if current num is greater than previous num
            return false;                                       // return false         
        }
    }
    return true;                                           // return true if dont see any false              
}

int find_max(int arr[], int size){
    if (size <= 0){                                         // if array is empty
        return 0;                                                   // return 0
    }

    int max_value = arr[0];                                 // assume first num is max
    for (int i = 1; i < size; i++){                         // iterating through array              
        if (arr[i] > max_value){                             // if current num is greater than max
            max_value = arr[i];                             // set max to current num
        }
    }
    return max_value;                                       // return max           
}

int strlenm(char arr[], int max_length){
    for (int i = 0; i <= max_length; i++){                  // iterating through array
        if (arr[i] == '\0'){                                // if current num is null
            return i;                                       // return i         
        }
    }
    return -1;                                              // return -1 if dont see null                
}

unsigned int strcnt(char arr[]){
     int count = 0;                                         // init count
    bool in_word = false;                                   // init in_word in order to tell if the current char is in a word        

    int i = 0;
    while (arr[i] != '\0'){                                 // iterating through array until null
        char c = arr[i];                                     // current char
        bool ender = (c == ' ' || c == '\t' || c == '\n' || c == '-');              // if current char is an ender, set ender

        if (ender){                                         // if current char is an ender          
            in_word = false;                                // set in_word to false     
        } else if (in_word == false){                       // if current char is not in a word
            count++;                                        // increment count
            in_word = true;                                 // set in_word to true
        }
        i++;                                                // increment i
    }

    return count;
}

int strfind(char arr[], char target){ 
    for (int i = 0;; i++){                                  // iterating through array
        if (arr[i] == target){                              // if current char is target
            return i;                                           // return index
        }
        if (arr[i] == '\0'){                                // if current char is null
            break;                                          // break                
        }
    }
    return -1;                                              // return -1 if dont see target
}
