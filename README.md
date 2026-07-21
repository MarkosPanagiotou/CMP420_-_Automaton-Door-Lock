AUTOMATON DOOR LOCK - ΘΕΜΑ 1

ΠΕΡΙΕΧΟΜΕΝΑ
- code.ino               Τελικός κώδικας Arduino με σχόλια
- README.txt             Οδηγίες εκτέλεσης και wiring
- report.docx            Αναφορά σε Word
- report.pdf             Αναφορά 2-3 σελίδων
- wiring_diagram.png     Σχέδιο συνδέσεων
- dfa_diagram.png        Διάγραμμα DFA
- example_execution.png  Παράδειγμα εκτέλεσης

ΣΚΟΠΟΣ
Το project υλοποιεί ένα απλό ηλεκτρονικό "door lock" με DFA.
Ο χρήστης δίνει sequence με τα σύμβολα A και B.
Το σύστημα κάνει ACCEPT μόνο όταν το sequence τελειώνει σε ABA.

PINS ΠΟΥ ΧΡΗΣΙΜΟΠΟΙΟΥΜΕ
Button A   -> D2
Button B   -> D4
Green LED  -> D8
Red LED    -> D12

WIRING
Button A:
- σύμφωνα με το ήδη δοκιμασμένο setup: signal στο D2 και η άλλη πλευρά στο κύκλωμα του button προς GND/τροφοδοσία όπως στο breadboard που δοκιμάστηκε.

Button B:
- signal στο D4 με το ίδιο button wiring.

Green LED:
D8 -> αντίσταση 220Ω -> μακρύ ποδαράκι LED
κοντό ποδαράκι LED -> GND

Red LED:
D12 -> αντίσταση 220Ω -> μακρύ ποδαράκι LED
κοντό ποδαράκι LED -> GND

Σημαντικό:
Όλα τα GND πρέπει να είναι κοινά.

ΠΩΣ ΤΟ ΤΡΕΧΟΥΜΕ
1. Συνδέουμε το Arduino UNO με USB.
2. Ανοίγουμε το Arduino IDE.
3. Ανοίγουμε το αρχείο code.ino.
4. Tools -> Board -> Arduino Uno.
5. Tools -> Port -> επιλέγουμε τη θύρα του Arduino.
6. Πατάμε Upload.
7. Ανοίγουμε Tools -> Serial Monitor.
8. Επιλέγουμε 9600 baud.

TEST ΑΠΟ SERIAL MONITOR
- Γράφουμε A, μετά B, μετά A.
- Περιμένουμε 2 δευτερόλεπτα.
- Πρέπει να εμφανιστεί ACCEPT και να ανάψει το πράσινο LED.

Για νέο test γράφουμε R.

Παράδειγμα REJECT:
A -> B -> B -> A
Μετά από 2 δευτερόλεπτα ανάβει το κόκκινο LED.

TESTS ΓΙΑ ΠΑΡΟΥΣΙΑΣΗ
ACCEPT:
1. ABA
2. AABA
3. BABA

REJECT:
4. ABBA
5. BBAB

DFA
Q0 = αρχική κατάσταση
Q1 = το χρήσιμο suffix είναι A
Q2 = το χρήσιμο suffix είναι AB
Q3 = το sequence τελειώνει σε ABA (ACCEPT)

Μεταβάσεις:
Q0: A->Q1, B->Q0
Q1: A->Q1, B->Q2
Q2: A->Q3, B->Q0
Q3: A->Q1, B->Q2

Δες επίσης το wiring_diagram.png.
