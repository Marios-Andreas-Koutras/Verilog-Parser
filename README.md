# Verilog-Parser
### Περιεχόμενα

- Φάκελος source_files: Περιέχει τα αρχεία του προγράμματος
  - config.hpp: Περιέχει τα include των βιβλιοθηκών που χρησιμοποιούνται και σημαντικά defines για τη λειτουργία του προγράμματος.
  - GateTypes.hpp & GateTypes.cpp: Ορισμοί και υλοποιήσεις των κλάσεων wire και gate.
  - utility.hpp & utility.cpp: Ορισμοί και υλοποιήσεις συναρτήσεων σημαντικών για τη λειτουργία του προγράμματος.
  - VerilogParser.cpp: Αρχείο με τη main και τις υλοποιήσεις των συναρτήσεων που διαβάζουν ένα αρχείο και το προσομοιώνουν.
  - Makefile
- README.md

#### Σημείωση: Το μεγαλύτερο μέρος του documentation των παραπάνω συναρτήσεων και κλάσεων βρίσκεται κυρίως στα σχόλια του κώδικα.

### Υπολογισμός SER
Οι συναρτήσεις simulate() και simulate_with_SETs() επιστρέφουν έναν 2D δυναμικό πίνακα του τύπου unsigned short**. Κάθε στήλη του
πίνακα αναπαριστά και ένα Primary Output. Η συνάρτηση calculate_SER() συγκρίνει αυτούς τους 2 πίνακες ανά στήλη και υπολογίζει το SER
ανα πύλη και τέλος το γενικό SER του κυκλώματος.

### Makefile
Προς διευκόλυνσή σας το Makefile παρέχει απλές εντολές για το compilation και το τρέξιμο των αρχείων
- `make build` ή `make`: Compile
- -Αλλιώς `g++ -Wall -g VerilogParser.cpp GateTypes.cpp utility.cpp -o v` και `./v`
  
- `make run`: Execute
- `make clean`: Καθαρισμός εκτελέσιμου και terminal
