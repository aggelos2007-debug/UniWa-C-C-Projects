#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void menu(int N, int *arr);
int *createArray(int *N);
void fillArray(int N, int *arr);
void serialSearch(int N, int *arr);
int *arrCopy(int N, int *arr);
int *sortArrCopy(int N, int *copyArr);
void dialSearch(int N, int *arr);
void mergeArr(int N, int *arr);
void printArr(int N, int *arr);
void saveArrFile(int N, int *arr);
void uploadArrFile(int N, int *arr);
void freeArr(int *arr);


int main(int argc, char *argv[]) {
    srand(time(NULL));
    int N;
    int *arr = createArray(&N);
    fillArray(N, arr);
    menu(N, arr);
    freeArr(arr);
    return 0;
}

//Μενού επιλογών με έξοδο από βρόχο την τιμή 0 που είναι η Έξοδος στο μενού
void menu(int N, int *arr) {
    int choice; //δήλωση εκτός βρόχου για να μην χάνετε η τιμή του αν κάνω πολλά cases σε ένα τρέξιμο του προγράμματος
    int *sortedArr = NULL; //τον φτιάχνω να υπάρχει εκτός της επανάληψης για να μην χάνετε κάθε φορά το περιεχόμενο του όταν διαλέγω ένα καινούργιο case και του βάζω * για να κρατήσει την διεύθυνσή του (σε περίπτωση που τον χρειαστώ στην συνέχεια σε δυαδική αναζήτηση και συγχώνευση) και NULL γιατί δεν έχει ταξινομηθεί ακόμα
    do {
        printf("----------ΜΕΝΟΥ ΕΠΙΛΟΓΩΝ ΠΙΝΑΚΑ----------\n\n");
        printf("1. Σειριακή Αναζήτηση στοιχείου\n");
        printf("2. Ταξινόμηση αντίγραφου του πίνακα\n");
        printf("3. Δυαδική αναζήτηση στον ταξινομημένο πίνακα\n");
        printf("4. Συγχώνευση ταξινομημένων πινάκων\n");
        printf("5. Εκτύπωση περιεχομένων του πίνακα\n");
        printf("6. Αποθήκευση πίνακα σε αρχείο\n");
        printf("7. Φόρτωση πίνακα από αρχείο\n");
        printf("0. Έξοδος\n\n");
        printf("Παραχωρήστε την τιμή της επιλογής που θα θέλατε να εκτελεστεί: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Επιλέξατε την Σειριακή Αναζήτηση στοιχείου...\n\n");
                serialSearch(N, arr);
                break;
            case 2:
                printf("Επιλέξατε την Ταξινόμηση αντίγραφου του πίνακα...\n\n");
                if(sortedArr != NULL) free(sortedArr);//αυτό το βάζω σε περίπτωση που βρίσκεται ήδη άλλος προηγούμενος ταξινομημένος πίνακας στο sortedArr
                sortedArr = sortArrCopy(N, arr);
                break;
            case 3: 
                printf("Επιλέξατε την Δυαδική αναζήτηση στον ταξινομημένο πίνακα...\n\n");
                if(sortedArr == NULL) { //ο έλεγχος εδώ είναι απαραίτητος γιατί αν δεν είχαμε ταξινομημένο πίνακα δεν θα εκτελούταν σωστά η δυαδική αναζήτηση σε ταξινομημένο πίνακα
                    sortedArr = sortArrCopy(N, arr);
                }
                dialSearch(N, sortedArr);
                break;
            case 4: 
                printf("Επιλέξατε την Συγχώνευση ταξινομημένων πινάκων...\n\n");
                if(sortedArr == NULL) {
                    sortedArr = sortArrCopy(N, arr);
                }                    
                mergeArr(N, sortedArr);
                break;
            case 5:
                printf("Επιλέξατε την Εκτύπωση περιεχομένων του πίνακα...\n\n");
                printArr(N, arr);
                break;
            case 6:
                printf("Επιλέξατε την Αποθήκευση πίνακα σε αρχείο...\n\n");
                saveArrFile(N, arr);
                break;
            case 7:
                printf("Επιλέξατε την Φόρτωση πίνακα από αρχείο...\n\n");
                uploadArrFile(N, arr);
                if(sortedArr != NULL) { //ο έλεγχος εδώ είναι απαραίτητος γιατί δεχόμαστε νέο πίνακα από αρχείο οπότε πρέπει να ελευθερωθεί η νέα διεύθυνση του ταξινομημένου πίνακα ώστε να τα ξανακάνουμε όλα από την αρχή αν χρειαστεί
                    free(sortedArr);
                    sortedArr = NULL;
                }
                break;
            case 0:
                printf("Έξοδος προγράμματος...\n");
                break;
            default:
                printf("Η επιλογή αυτή δεν υπάρχει...\n");
        }
    } while(choice != 0);
    if(sortedArr != NULL) free(sortedArr);
}


//Διαβάζει το Ν ως δείκτης για να κρατήσει η τιμή του σε όλες τις συναρτήσεις που είναι χρήσιμος
int *createArray(int *N) {
    printf("Παραχωρήστε το μέγεθος του πίνακα: ");
    scanf("%d", N); //εδώ δεν βάζω & γιατί έχω περάσει ήδη ως όρισμα την διεύθυνση του Ν
    printf("\n");
    int *a = malloc((*N) * sizeof(int)); //εδώ επειδή δέχεται την διεύθυνση του Ν για να μπορεί να την επιστρέψει στη main ξαναβάζω * γιατί θέλω την τιμή του
    if(a == NULL) {
        printf("Σφάλμα στην δημιουργία του πίνακα...\n\n");
        exit(1);
    }
    return a;
}

//Γέμισμα πίνακα με Ν τυχαίους αριθμούες εύρους 30-500
void fillArray(int N, int *arr) {
    for(int i = 0; i < N; i++) {
        *(arr + i)  = rand() % 471 + 30; //0-470 και + 30 για το κάτω όριο
    }
}


//Εκτελεί σειριακή αναζήτηση σε αριθμό που θα δώσει για αναζήτηση ο χρήστης και εμφανίζει το στοιχείο στην ακριβή του θέση στον πίνακα
void serialSearch(int N, int *arr) {
    printf("Παραχωρήστε στοιχείο που θέλετε να αναζητηθεί σειριακά: ");
    int s;
    scanf("%d", &s);
    int p = 0;
    for(int i = 0; i < N; i++) {
        if(*(arr + i) == s) {
            p = i+1;
            printf("Το στοιχείο %d βρέθηκε στη θέση %d \n\n", s, p);
        }
    }
    if(p == 0) {
        printf("Το στοιχείο δεν βρέθηκε στον πίνακα\n\n");
    }
}


//Δημιουργεί αντίγφραφο του πίνακα Ν θέσεων και τον επιστρέφει για ταξινόμηση αντίγραφου του αρχικού πίνακα
int *arrCopy(int N, int *arr) {
    int *copyArr = malloc(N * sizeof(int));
    if(copyArr == NULL) {
        printf("Σφάλμα δημιουργίας αντίγραφου πίνακα...\n\n");
        exit(1);
    }
    for(int i = 0; i < N; i++) {
        *(copyArr + i) = *(arr + i);
    }
    return copyArr;
}


//Επιστρέφει ταξινομημένο αντίγραφο του πίνακα που υλοποιήθηκε στις δύο παρπαπάνω συναρτήσεις (χρησιμοποίησα countin sort καθώς αλγοριθμικά είναι πιο γρήγορος από το quickSort και ιδανικός καθώς έχουμε έυρος τιμών) με τον αρχικό πίνακα να μένει ανέπαφος
int *sortArrCopy(int N, int *copyArr) {
    int *cpyArr = arrCopy(N, copyArr);
    int *arrCounter = calloc(471, sizeof(int));
    if(arrCounter == NULL) {
        printf("Προέκυψε πρόβλημα στην δέσμευση μνήμης του πίνακα...\n\n");
        exit(1);
    }
    for(int i = 0; i < N; i++) {
        int value = *(cpyArr + i);
        int n = value - 30; //η τιμή του πίνακα γίνεται μετρητής του πίνακα που μετράει πόσες φορές (2+ φορές) μέσα στον πίνακα το ίδιο στοιχείο (πχ. 30 θέση 0 στον arrCounter)
        *(arrCounter + n) += 1;
    }
    int m = 0;
    for(int j = 0; j < 471; j++) { //χτίσιμο ταξινομημένων που ξεκινάει από το 0 έως το 470 στοιχείο του arrCounter και τα κάνει ξανά τιμές 30-500 ταξινομημένα στι αντίγραφο του πίνακα
        for(int k = 0; k < *(arrCounter + j); k++) {
            *(cpyArr + m) = j + 30; //κάνει ανάποδα το παραπάνω αντί για -30 σε +30(τιμή σε στοιχείο)
            m++;
        }
    }
    printf("Ταξινομημένος πίνακας: \n\n");
    printArr(N, cpyArr);
    freeArr(arrCounter);
    return cpyArr;
}


//Δυαδική αναζήτηση στον ταξινομημένο πίνακα (η δυαδική αναζήτηση δουλεύει μόνο με ταξινομημένους πίνακες)
void dialSearch(int N, int *arr) {
    int low = 0;
    int high = N-1;
    int mid;
    int found = 0;
    printf("Εισάγεται την τιμή που θέλετε να αναζητήσετε μέσα στον πίνακα: ");
    int target;
    scanf("%d", &target);
    while(low <= high && found == 0) {
        mid = (low+high) / 2;
        if(*(arr + mid) == target) {
            found = 1;
            printf("Το στοιχείο %d βρέθηκε στη θέση %d του πίνακα\n\n", target, mid + 1);
        }
        else if(*(arr + mid) < target) {
            low = mid + 1;
        }
        else if(*(arr + mid) > target) {
            high = mid - 1;
        }    
    }
    if(found == 0) {
        printf("Το στοιχείο δεν βρέθηκε στον πίνακα...\n\n");
    }
}


//Συγχώνευση των δύο ταξινομημένων πινάκων σε άλλο πίνακα μεγέθους 2Ν, τον τυπώνει και στο τέλος του ελευθερώνει από την μνήμη
void mergeArr(int N, int *arr) {
    int *temp = malloc(N * sizeof(int));
    if(temp == NULL) {
        printf("Σφάλμα δημιουργίας νέου πίνακα για συγχώνευση...\n\n");
        exit(1);
    }
    fillArray(N, temp);
    int *cpyTemp = sortArrCopy(N, temp);
    int M = 2 * N;
    int *mergedArr = malloc(M * sizeof(int));    
    if(mergedArr == NULL) {
        printf("Σφάλμα δημιουργίας συγχωνευμένου πίνακα...\n\n");
        exit(1);
    }
    int i = 0, j = 0, k = 0;
    while(i < N && j < N) { //γεμίζει τον νέο 2*Ν πίνακα μέχρι να τελείωσει κάποιος από τους δύο πίνακες
        if(*(arr + i) <= *(cpyTemp + j)) {
            *(mergedArr + k) = *(arr + i);
            i++;
        } else {
            *(mergedArr + k) = *(cpyTemp + j);
            j++;
        }
        k++;
    }
    while(i < N) { /*Γεμίζε τον υπόλοιπο συγχωνευμένο πίνακα με στοιχεία που μπορεί να έχουν απομείνει σε έναν από τους δύο πίνακες*/
        *(mergedArr + k) = *(arr + i);
        i++;
        k++;
    }
    while(j < N) {//Το ίδιο και εδώ
        *(mergedArr + k) = *(cpyTemp + j);
        j++;
        k++;
    }
    printf("Συγχωνευμένος πίνακας: \n");
    printArr(M, mergedArr);
    freeArr(temp);
    freeArr(cpyTemp);
    freeArr(mergedArr);
}


//Τυπώνει των πίνακα στοιχείο προς στοιχείο
void printArr(int N, int *arr) {
    for(int i = 0; i < N; i++) {
        printf("%d\n", *(arr + i));
    }
    printf("\n");
}


//Αποθηκεύει τον πίνακα σε δυαδικό αρχείο και ζητάει το όνομα από τον χρήστη
void saveArrFile(int N, int *arr) {
    printf("Εισάγετε το όνομα του αρχείου που θα θέλατε να αποθηκεύσετε τον πίνακα: ");
    char *filename = malloc(50 * sizeof(char));
    if(filename == NULL) {
        printf("Το αρχείο απέτυχε να φτιαχτεί...\n\n");
        exit(1);
    }
    scanf("%s", filename);
    FILE *fp = fopen(filename, "wb");
    if(fp == NULL) {
        fprintf(stderr, "ΣΦΑΛΜΑ: Το αρχείο δεν άνοιξε για γράψιμο...\n\n");
        exit(1);
    }
    fwrite(arr, sizeof(int), N, fp);//γράφει όλα τα στοιχεία με μία κλήση
    fclose(fp);
    free(filename);
}


//Φορτώνει τον πίνακα από δυαδικό πίνακα αντικαθιστόντας τα προηγούμενα στοιχεία του πίνακα αν υπήρχαν πριν
void uploadArrFile(int N, int *arr) {
    printf("Εισάγετε το όνομα του αρχείου που θέλετε να φορτώσετε τον πίνακα (από το αρχείο στον πίνακα): ");
    char *filename = malloc(50 * sizeof(char));
    if(filename == NULL) {
        printf("Το αρχείο απέτυχε να φτιαχτεί...\n\n");
        exit(1);
    }
    scanf("%s", filename);
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL) {
        fprintf(stderr, "ΣΦΑΛΜΑ: Το αρχείο δεν άνοιξε για φόρτωση...\n\n");
        exit(1);
    }
    fread(arr, sizeof(int), N, fp);//διαβάζει τα στοιχεία και τα βάζει απευθείας στον πίνακα
    fclose(fp);
    free(filename);
}


//Αποδεσμεύει δυναμικά τον πίνακα από την μνήμη
void freeArr(int *arr) {
    free(arr);
}