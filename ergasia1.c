#include <stdio.h>
#include <stdlib.h>

char **createArray(int rows, int cols);
void freeArray(char **array, int rows);
void fill(char **arr, FILE *fp); 
void printer(char **arr);
int checkRows(char **arr);
int checkCols(char **arr);
int checkBox(char **arr);
int check(char **arr);
int isValid(char **arr, int row, int col, char y);
int solve(char **arr);


int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Δεν δόθηκε όνομα αρχείου στην γραμμή εντολών\n");
        exit(1);
    }
    char *fname= argv[1];
    FILE *fp = fopen(fname, "r");
    if(fp == NULL) {
        printf("Το αρχείο δεν άνοιξε\n");
        exit(1);
    }
    char **arr = createArray(9, 9);
    if(arr == NULL) {
        printf("Υπάρχει πρόβλημα στην δέσμευση της μνήμης...\n");
        exit(1);
    }
    fill(arr, fp);
    printer(arr);
    if(check(arr) == 1) {
        if(solve(arr)) {
            printf("\n");
            printer(arr);
        }
        else {
            printf("\nΤο Σουντόκου δεν μπορεί να λυθεί...\n");
        }
    }
    else {
        printf("\nΤο Σουντόκου είναι μη έγκυρο για λύση...\n");
    }
    freeArray(arr, 9);
    return 0;
}

//Δημιουργεί τον πίνακα με διπλούς δείκτες(αφού είναι δυσδιάστατος) από χαρακτήρες
char **createArray(int rows, int cols) {
    char **arr = malloc(rows * sizeof(char *));
    if(arr == NULL) {
        return NULL;
    }
    for(int i = 0; i < rows; i++) {
        arr[i] = malloc(cols * sizeof(char));
        if(arr[i] == NULL) {
            return NULL;
        }
    }
    return arr;
}

//Αποδεσμεύει τον χώρο στην μνήμη που έχει πιάσει ο πίνακας
void freeArray(char **array, int rows) {
    for(int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
}

//Διαβάζει το αρχείο κειμένου με τις τιμές (αν βρίσκονται εντός ορίων 0-9) του Σουντόκου και τις τοποθετεί μέσα στον πίνακα
void fill(char **arr, FILE *fp) {
    if(fp == NULL) {
        printf("Το αρχείο δεν άνοιξε για διάβασμα...\n");
        exit(1);
    }
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) {
            int c = fgetc(fp);
            if(c == EOF) {
                printf("Το αρχείο τελείωσε...\n");
                exit(1);
            }
            if(c < '0' || c > '9') {
                printf("Ο χαρακτήρας είναι εκτός επιτρεπτών όριο τιμών του Σουντόκου(0-9)...\n");
                exit(1);
            }
            else {
                arr[i][j] = c;
            }
        }
        if(fgetc(fp) != '\n') {
            printf("Η γραμμή δεν έχει ακριβώς 9 χαρακτήρες...\n");
            exit(1);
        }
    }
    if(fgetc(fp) != EOF) {
        printf("Το αρχείο έχει περισσότερες από 9 γραμμές...\n");
        exit(1);
    }
    fclose(fp);
}

//Γράφει τα στοιχεία στην οθόνη ένα-ένα
void printer(char **arr) {
    for(int i= 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) {
            printf("%c", arr[i][j]);
        }
        printf("\n");
    }
}

/*Οι επόμενες συναρτήσεις ελέγχουν και ψάχνουν αν υπάρχουν μία οι περισσότερες φορές οποιαδήποτε τιμή και γυρνάνε πάντα μεταβλητή int για να δούνε αν είναι έγκυρος ή όχι ο έλεγχος*/

//Ελέγχει αν υπάρχει κάποια τιμή μία ή περισσότερες φορές σε κάποια γραμμή
int checkRows(char **arr) {
    int valid = 1;
    for(int i = 0; i < 9; i++) {
        int *counter = calloc(10, sizeof(int));
        for(int j = 0; j < 9; j++) {
            int v = arr[i][j] - '0';
            if(v == 0) {
                continue;
            }
            else if(counter[v] >= 1) {
                printf("Ο αριθμός %d υπάρχει δύο ή περισσότερες φορές στην γραμμή %d \n", v, i+1);
                valid = 0;
            }
            counter[v]++;
        }
        free(counter);
    }
    return valid;
}

//Ελέγχει αν υπάρχει κάποια τιμή μία ή περισσότερες φορές σε κάποια στήλη
int checkCols(char **arr) {
    int valid = 1;
    for(int j = 0; j < 9; j++) {
        int *count = calloc(10, sizeof(int));
        for(int i = 0; i < 9; i++) {
            int n = arr[i][j] - '0';
            if(n == 0) {
                continue;
            }
            else if(count[n] >= 1) {
                printf("Ο αριθμός %d υπάρχει δύο ή περισσότερες φορές στην στήλη %d \n", n, j+1);
                valid = 0;
            }
            count[n]++;
        }
        free(count);
    }
    return valid;
}

//Ελέγχει αν υπάρχει κάποια τιμή μία ή περισσότερες φορές σε κάποιο κουτί
int checkBox(char **arr) {
    int valid = 1;
    for(int br = 0; br < 3; br++) {
        for(int bc = 0; bc < 3; bc++) {
            int *boxcount = calloc(10, sizeof(int));
            for(int bi = 0; bi < 3; bi++) {
                for(int bj = 0; bj < 3; bj++) {
                    int x = arr[br*3 + bi][bc*3 + bj] - '0'; /*εδώ το *3 χρησιμοποιείτε γιατί τις θέσεις των κουτιών στο Σουντόκου τις χωρίζουμε σε άλλα μεγαλύτερα κουτία που τα περιέχουν, και τα +bi,bj τα χρησιμοποιούμε κάθε φορά για να περάσουμε από όλα τα στοιχεία του κουτιού πο βρισκόμαστε, επίσης βάζω -'0' γιατί έχουμε ακέραια μεταβλητή*/
                    if(x == 0) {
                        continue;
                    }
                    else if(boxcount[x] >= 1) {
                        printf("Ο αριθμός %d υπάρχει δύο ή περισσότερες φορές στο κουτί (γραμμή κουτιών %d,στήλη κουτιών %d) \n", x, br+1, bc+1);
                        valid = 0;
                    }
                    boxcount[x]++;
                }
            }
            free(boxcount);
        }
    }
    return valid;
}

//Αυτή η συνάρτηση χρησιμεύει γιατί τις καλεί όλες τις προηγούμενες και τις ελέγχει μαζί για να βγάλει τελικό συμπέρασμα
int check(char **arr) {
    int r = checkRows(arr);
    int c = checkRows(arr);
    int b = checkBox(arr);
    if(r == 1 && c == 1 && b == 1) {
        return 1;
    }
    else {
        return 0;
    }
}

//Τσεκάρει αν μπορεί να βάλει έναν αριθμό σε μια συγκεκριμένη θέση, ελέγχοντας γραμμές, στήλες, κουτιά
int isValid(char **arr, int row, int col, char y) {
    for(int j = 0; j < 9; j++) {
        if(arr[row][j] == y) return 0;
    }
    for(int i = 0; i < 9; i++) {
        if(arr[i][col] == y) return 0;
    }
    int startRow = (row/3) * 3;//εδώ το /3 βοηθαέι να βρούμε το κουτί αφού έχουμε 9x9 Σουντόκου και το *3 το πρώτο στοιχείο στην πάνω αριστερά γωνία ώστε να προσπελάσουμε το κουτί από την αρχή του
    int startCol = (col/3) * 3;// το ίδιο και εδώ αλλά με στήλες
    for(int vi = 0; vi < 3; vi++) {
        for(int vj = 0; vj < 3; vj++) {
            if(arr[startRow + vi][startCol + vj] == y) return 0;//εδώ προσθέτουμε τα vi-vj για να προσπελάσουμε όλο το κουτί από την αρχή(startRow/Col)
        }
    }
    return 1;
}


/*Εδώ λύνω το Σουντόκου βήμα βήμα περνόντας από όλα του τα στοιχεία μέχρι να βρούμε '0', αν 
βρεθεί '0' δηλαδή κενό κουτί τότε ξεκινάμε να δοκιμάζουμε τιμές '1'-'9' αφού πρώτα ελέγχξουμε με την βοήθεια
της συνάρτησης isValid αν μπορώ να βάλω την συγκεκριμένη τιμή που διάλεξα εφόσον δεν υπάρχει σε καμία γραμμή, στήλη, κουτί 
η ίδια. Στην περίπτωση που μπορούμε να βάλουμε μια τιμή '1'-'9' λύνουμε αναδρομικά και τον υπόλοιπο πίνακα μέχρι να είναι 
όλες οι τιμές σωστά τοποθετημένες. Αν προκύψει κάποια τιμή να εμποδίζει κάποια επόμενη τοποθέτηση τιμής τότε επιστρέφουμε 0 
για να πάμε ένα βήμα πίσω και να ξαναφήσουμε κενό το συγκεκριμένο κουτάκι τιμής στον πίνακα. Αν ωστόσο δεν υπάρξει λάθος επιστρέφουμε 1 
και τελείωνει η λύση του Σουντόκου. Επίσης επιστρέφουμε 0 αν δεν μπορούμε να βάλουμε καμία τιμή σε κάποιο κουτάκι 
με αποτέλεσμα ολόκληρο το Σουντόκου εξαρχής να είναι λάθος φτιαγμένο. Αν πάλι δεν υπάρχει κανένο κενό κουτάκι τότε απλά επιστρέφουμε 1
και λύθηκε πάλι το Σουντόκου.*/
int solve(char **arr) {
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++) {
            if(arr[i][j] == '0') {
                for(char val = '1'; val <= '9'; val++) {
                    if(isValid(arr, i, j, val)) {
                        arr[i][j] = val;
                        if(solve(arr)) return 1;
                        arr[i][j] = '0';
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}