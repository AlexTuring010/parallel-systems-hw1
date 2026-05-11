#!/bin/bash

# Δυναμικό path για το script και τα άλλα directories
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
EXECUTABLE="$PROJECT_DIR/bin/montecarlo"
DATA_DIR="$PROJECT_DIR/data"

# Πίνακες για δοκιμές
DARTS_LIST=(100000 1000000 10000000 100000000)
THREADS_LIST=(1 2 4 8 16)

# Εκτέλεση δοκιμών για κάθε κατηγορία darts
for darts in "${DARTS_LIST[@]}"; do
    # Δημιουργία αρχείου CSV για κάθε αριθμό darts
    DATA_FILE="$DATA_DIR/collected_data_for_${darts}_darts.csv"
    
    # Δημιουργία αρχείου CSV (εάν δεν υπάρχει ήδη) με κεφαλίδες
    if [ ! -f "$DATA_FILE" ]; then
        echo "darts,threads,serial_time,parallel_time,speedup" > "$DATA_FILE"
    fi

    if [ -f "$DATA_FILE" ]; then
        rm "$DATA_FILE"
        echo "darts,threads,serial_time,parallel_time,speedup" > "$DATA_FILE"
    fi

    # Εκτέλεση των δοκιμών για τον συγκεκριμένο αριθμό darts
    for threads in "${THREADS_LIST[@]}"; do
        # Μεταβλητές για τους συνολικούς χρόνους
        TOTAL_SERIAL_TIME=0
        TOTAL_PARALLEL_TIME=0

        # Επαναλάβετε την εκτέλεση 4 φορές για να υπολογίσετε το μέσο χρόνο
        for i in {1..4}; do
            # Εκτέλεση του προγράμματος
            OUTPUT=$("$EXECUTABLE" "$darts" "$threads")
            
            # Ανάλυση αποτελεσμάτων με χρήση grep και awk
            SERIAL_TIME=$(echo "$OUTPUT" | grep "Time taken (serial)" | awk '{print $4}')
            PARALLEL_TIME=$(echo "$OUTPUT" | grep "Time taken (parallel)" | awk '{print $4}')
            
            # Άθροιση των χρόνων
            TOTAL_SERIAL_TIME=$(echo "$TOTAL_SERIAL_TIME + $SERIAL_TIME" | bc)
            TOTAL_PARALLEL_TIME=$(echo "$TOTAL_PARALLEL_TIME + $PARALLEL_TIME" | bc)
        done

        # Υπολογισμός μέσου όρου χρόνου
        AVERAGE_SERIAL_TIME=$(echo "$TOTAL_SERIAL_TIME / 4" | bc -l)
        AVERAGE_PARALLEL_TIME=$(echo "$TOTAL_PARALLEL_TIME / 4" | bc -l)

        # Υπολογισμός Speedup
        SPEEDUP=$(echo "$AVERAGE_SERIAL_TIME / $AVERAGE_PARALLEL_TIME" | bc -l)
        
        # Εισαγωγή στο CSV για τον συγκεκριμένο αριθμό darts
        echo "$darts,$threads,$AVERAGE_SERIAL_TIME,$AVERAGE_PARALLEL_TIME,$SPEEDUP" >> "$DATA_FILE"
    done
done

echo "Τα δεδομένα συλλέχθηκαν και αποθηκεύτηκαν στα αντίστοιχα αρχεία στο $DATA_DIR."
