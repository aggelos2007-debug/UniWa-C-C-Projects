#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{ // Δημιουργία δομής για σημείο με ακέραιες μεταβλητές
    int x;
    int y;
} intpoint;

typedef struct
{ // Δημιουργία δομής για σημείο με δεκαδικές μεταβλητές
    double x;
    double y;
} doublepoint;

/*Η προσθήκη του & επιστρέφει το ίδιο το σημείο για δεκαδικές μεταβλητές*/

intpoint &findMax(intpoint *arr, int size)
{                                                               // Δημιουργία συνάρτησης που βρίσκει την μέγιστη απόσταση από την αρχή των αξόνων για ένα σημείο ακέραιων μεταβλητών επιστρέφοντας το ίδιο το σημείο
    double maxdist = sqrt(pow(arr[0].x, 2) + pow(arr[0].y, 2)); // Υπολογισμός της μέγιστης απόστασης για το πρώτο σημείο
    int maxindex = 0;
    for (int i = 1; i < size; i++)
    {
        double dist = sqrt(pow(arr[i].x, 2) + pow(arr[i].y, 2)); // Υπολογισμός απόστασης κάθε σημείου του πίνακα με ακέραιες μεταβλητές
        if (dist > maxdist)
        {
            maxdist = dist;
            maxindex = i;
        }
    }
    return arr[maxindex]; // Επιστροφή του ακέραιου σημείου με τη μέγιστη απόσταση
}

/*Η προσθήκη του & επιστρέφει το ίδιο το σημείο για δεκαδικές μεταβλητές ενώ παράλληλα εφαρμόζουμε τον πολυμορφισμό*/

doublepoint &findMax(doublepoint *arr, int size)
{                                                               // Δημιουργία συνάρτησης που βρίσκει την μέγιστη απόσταση από την αρχή των αξόνων για ένα σημείο με δεκαδικές μεταβλητές επιστρέγοντας το ίδιο το σημείο
    double maxdist = sqrt(pow(arr[0].x, 2) + pow(arr[0].y, 2)); // Υπολογισμός της μέγιστης απόστασης για το πρώτο σημείο
    int maxindex = 0;
    for (int i = 1; i < size; i++)
    {
        double dist = sqrt(pow(arr[i].x, 2) + pow(arr[i].y, 2)); // Υπολογισμός απόστασης κάθε σημείου του πίνακα με δεκαδικές μεταβλητές
        if (dist > maxdist)
        {
            maxdist = dist;
            maxindex = i;
        }
    }
    return arr[maxindex]; // Επιστροφή του δεκαδικού σημείου με τη μέγιστη απόσταση
}

int main()
{
    srand(time(NULL)); // Δίνουμε την εντολή στο πρόγραμμα να χρησιμοποιήσει την τυχαία προθήκη διαφορετικών αριθμών
    int N = 10;
    intpoint *intarray = new intpoint[N]; // Δυναμική δέσμευση μνήμης για πίνακα σημείων με ακέραιες μεταβλητές

    doublepoint *doublearray = new doublepoint[N]; // Δυναμική δέσμευση μνήμης για πίνακα σημείων με δεκαδικές μεταβλητές

    for (int i = 0; i < N; i++)
    {
        intarray[i].x = rand() % 11;                      // Γέμισμα πίνακα με τυχαίες ακέραιες τιμές για το x
        intarray[i].y = rand() % 11;                      // Γέμισμα πίνακα με τυχαίες ακέραιες τιμές για το y
        doublearray[i].x = (double)(rand() % 101) / 10.0; // Γέμισμα πίνακα με τυχαίες δεκαδικές τιμές για το x
        doublearray[i].y = (double)(rand() % 101) / 10.0; // Γέμισμα πίνακα με τυχαίες δεκαδικές τιμές για το y
    }

    intpoint &maxintpoint = findMax(intarray, N);          // Κλήση συνάρτησης για εύρεση του σημείου με τη μέγιστη απόσταση για τα ακέραια σημεία
    doublepoint &maxdoublepoint = findMax(doublearray, N); // Κλήση συνάρτησης για εύρεση του σημείου με τη μέγιστη απόσταση για τα δεκαδικά σημεία

    printf("Η μέγιστη απόσταση για τα ακέραια σημεία είναι: (%d, %d)\n", maxintpoint.x, maxintpoint.y);
    printf("Η μέγιστη απόσταση για τα δεκαδικά σημεία είναι: (%.1f, %.1f)\n", maxdoublepoint.x, maxdoublepoint.y);

    /*Χρησιμοποιούμε τα [] δίπλα στο delete για να απελευθερώσουμε ολόκληρο τον πίνακα*/

    delete[] intarray;    // Απελευθέρωση μνήμης για τον πίνακα ακέραιων σημείων
    delete[] doublearray; // Απελευθέρωση μνήμης για τον πίνακα δεκαδικών σημείων
    return 0;
}