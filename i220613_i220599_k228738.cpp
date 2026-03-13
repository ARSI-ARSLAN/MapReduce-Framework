
// Arslan Javed
// Zuhair Akber
// Saim Ahmed


#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <cstring>
#include <cctype>
#include <sstream>

using namespace std;

#define MAX_WORDS 100
#define MAX_WORD_LEN 20
#define MAX_THREADS 2
#define MAX_OCCURRENCES 100

struct KeyValue 
{
    char word[MAX_WORD_LEN];
    int occurrences[MAX_OCCURRENCES];
    int count;
};

KeyValue intermediate_results[MAX_WORDS];
int intermediate_count = 0;
sem_t semaphore;

void add_to_results(const char *word) 
{
    sem_wait(&semaphore);
    for (int i = 0; i < intermediate_count; i++) 
{
        if (strcmp(intermediate_results[i].word, word) == 0) 
{
            intermediate_results[i].occurrences[intermediate_results[i].count++] = 1;
            sem_post(&semaphore);
            return;
        }
    }
    strcpy(intermediate_results[intermediate_count].word, word);
    intermediate_results[intermediate_count].occurrences[0] = 1;
    intermediate_results[intermediate_count].count = 1;
    intermediate_count++;
    sem_post(&semaphore);
}

void *map(void *args) 
{
    char *data = (char *)args;
    cout << "\nMap Phase: Processing chunk: " << data << endl;
    char *token = strtok(data, " ");

    while (token != NULL) 
{
        for (int i = 0; token[i]; i++) 
{
            token[i] = tolower(token[i]);
        }
        cout << "  Mapping: " << token << endl;
        add_to_results(token);
        token = strtok(NULL, " ");
    }
    return NULL;
}

void split_input(const char *input, char *chunks[MAX_THREADS], int num_threads) 
{
    cout << "\nInput Splitting: Splitting input into " << num_threads << " chunks\n";

    // Split input into words
    stringstream ss(input);
    string words[MAX_WORDS];
    int word_count = 0;

    while (ss >> words[word_count]) 
{
        word_count++;
    }

    // Distribute words among chunks
    int words_per_chunk = word_count / num_threads;
    int extra_words = word_count % num_threads;
    int current_word = 0;

    for (int i = 0; i < num_threads; i++) 
{
        string chunk = "";
        int num_words = words_per_chunk + (i < extra_words ? 1 : 0);

        for (int j = 0; j < num_words; j++) 
{
            chunk += words[current_word++] + " ";
        }

        strcpy(chunks[i], chunk.c_str());
        cout << "  Chunk " << i + 1 << ": " << chunks[i] << endl;
    }
}

void shuffle() 
{
    cout << "\nShuffle Phase: Grouping intermediate key-value pairs by key\n";
    for (int i = 0; i < intermediate_count; i++) 
{
        cout << "  Grouping: " << intermediate_results[i].word << " with occurrences [";
        for (int j = 0; j < intermediate_results[i].count; j++) 
{
            cout << intermediate_results[i].occurrences[j];
            if (j < intermediate_results[i].count - 1)
                cout << ", ";
        }
        cout << "]" << endl;
    }
}

void reduce() 
{
    cout << "\nReduce Phase: Aggregating results\n";
    for (int i = 0; i < intermediate_count; i++) 
{
        int total = 0;
        for (int j = 0; j < intermediate_results[i].count; j++) 
{
            total = total + intermediate_results[i].occurrences[j];
        }
        cout << intermediate_results[i].word << ": " << total << endl;
    }
}

void process_test_case(const char *input, int num_threads) 
{
    cout << "\nProcessing Test Case: " << input << endl;

    char *chunks[MAX_THREADS];
    for (int i = 0; i < num_threads; i++) 
{
        chunks[i] = new char[strlen(input) + 1];
    }

    pthread_t threads[num_threads];
    sem_init(&semaphore, 0, 1);

    split_input(input, chunks, num_threads);

    for (int i = 0; i < num_threads; i++) 
{
        pthread_create(&threads[i], NULL, map, (void *)chunks[i]);
    }

    for (int i = 0; i < num_threads; i++) 
{
        pthread_join(threads[i], NULL);
    }

    shuffle();
    reduce();

    sem_destroy(&semaphore);

    for (int i = 0; i < num_threads; i++) 
{
        delete[] chunks[i];
    }
}
/*
// sem_init(&binaryLock, 0, 1); // binary semaphores
    sem_init(&binaryLock, 0, 3);  // counting semaphores

    pthread_create(&filterThread, NULL, filterWater, NULL);

    for (int i = 0; i < 5; i++) 
    {
        pthread_create(&persons[i], NULL, personGetWater, &personIds[i]);
    }

    pthread_join(filterThread, NULL);
    for (int i = 0; i < 5; i++) 
    {
        pthread_join(persons[i], NULL);
    }

    sem_destroy(&binaryLock);
*/
int main() 
{
    const char *test_cases[] = 
{
        "pizza burger pasta pasta pizza",
        "apple orange banana apple banana orange",
        "dog cat dog dog cat dog",
        "hello world hello world world hello",
        "map reduce map reduce map"
    };

    int num_test_cases = sizeof(test_cases) / sizeof(test_cases[0]);
    int num_threads = MAX_THREADS;

    for (int i = 0; i < num_test_cases; i++) 
{
        process_test_case(test_cases[i], num_threads);
    }

    return 0;
}

