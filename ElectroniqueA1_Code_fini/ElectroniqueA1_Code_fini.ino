// Définir les boutons, LEDs et autres variables
int button[4] = {2, 3, 4, 5};
int LedRouge[4] = {6, 7, 8, 9};
int LedVerte = 10;
int code[4];
int pos_code = 0;
bool isCodeCorrect = true;
String retinien;
String digital;
bool MaRight = false;
// Structure pour gérer les questions et réponses de MA1
struct QuestionMA {
  const char* question;
  const char* rep1;
  const char* rep2;
  const char* rep3;
  const int reponse;
};

// Définir un tableau de questions pour MA1
QuestionMA questionsMA1[] = {
    {"Donnez le nom du chien du PDG", "1 : Karamel", "2 : Yankee", "3 : Zeus", 2},
    {"Donnez la date de création de la société", "1 : 12/11/1995", "2 : 25/07/1997", "3 : 19/05/2002", 3},
    {"L'adresse du siège", "1 : Aix", "2 : Lyon", "3 : Marseille", 3}
};

// Définir les agents et leurs clés publiques pour MA5
const unsigned long MOD = 43 * 67;  // Petit nombre premier pour la simplicité

struct Agent {
    const char* name;
    unsigned long publicKey;
};
Agent agents[] = {
  {"A", 1010},
  {"B", 1011},
  {"C", 0001},
  {"D", 0111},
  {"E", 1101},
  {"F", 1110},
  {"H", 0000},
  {"I", 1000},
  {"J", 100},
  {"K", 1001},
  {"L", 0010},
  {"M", 1100},
  {"N", 1111},
  {"O", 0101},
  {"P", 0110},
  {"Q", 0011}
};
int agentCount = sizeof(agents) / sizeof(agents[0]);

// Prototype des fonctions pour les différentes méthodes d'authentification
unsigned long modExp(unsigned long base, unsigned long exp, unsigned long mod);
/*void MA1();
void MA2();
void MA3();
void MA4();
void MA5Basique();
void MA5Avancee();
void afficherErreur();
void resetSystem();
void afficherCode();*/

// Nouvelle variable pour gérer le niveau de sécurité
int niveauSecurite = 3;  // Définir ici le niveau de sécurité, par exemple 3

// niveaux de sécurités
void niv1() {
  MA1();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA3();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert");
}

void niv2() {
  MA1();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA4();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert");
}

void niv3() {
  MA2();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA4();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert ");
}

void niv4() {
  MA1();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA2();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA3();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA4();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert");
}

void niv5() {
  MA1();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA2();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA3();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA4();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA5Basique();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert");
}

void niv6() {
  MA1();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA2();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA5Basique();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  MaRight = false;
  MA5Avancee();
  delay(500);
  if (MaRight == false) {
    exit(0);
  }
  Serial.println("Coffre ouvert");
}

// Function for modular exponentiation: calculates (base^exp) % mod
unsigned long modExp(unsigned long base, unsigned long exp, unsigned long mod) {
    unsigned long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    pinMode(button[i], INPUT_PULLUP);
    pinMode(LedRouge[i], OUTPUT);
    digitalWrite(LedRouge[i], LOW);
  }
  pinMode(LedVerte, OUTPUT);
  digitalWrite(LedVerte, LOW);
  
  switch (niveauSecurite) {
    case 1:
      niv1();
      break;
    case 2:
      niv2();
      break;
    case 3:
      niv3();
      break;
    case 4:
      niv4();
      break;
    case 5:
      niv5();
      break;
    case 6:
      niv6();
      break;
    default:
      Serial.println("Niveau de securite invalide");
      break;
  }
}

void loop() {
  // Boucle principale vide ou des tests supplémentaires peuvent être effectués.
}

// Fonction MA1
void MA1() {
  bool Error = false;
  Serial.println("Bienvenue dans MA1. Répondez correctement aux questions :");

  for (int i = 0; i < 3; i++) {
    QuestionMA currentQuestion = questionsMA1[i];

    Serial.println(currentQuestion.question);
    Serial.println(currentQuestion.rep1);
    Serial.println(currentQuestion.rep2);
    Serial.println(currentQuestion.rep3);

    while (Serial.available() == 0) {}
    int response = Serial.parseInt();

    if (response != currentQuestion.reponse) {
      afficherErreur();
      Error = true; 
      
    } else {
      Serial.println("Bonne réponse !");
    }
  }
  if (Error == true){
  Serial.println("Vous vous etes trompe");
  }
  else {
   MaRight = true; 
   Serial.println("Toutes les réponses sont correctes !");
  }
}

// Fonction MA2 - Initialiser un code de sécurité (version améliorée)
void MA2() {
  Serial.println("Bienvenue dans MA2. Entrez un code à 4 chiffres.");

  // Générer code aléatoire (1..4)
  // NOTE: mieux appeler randomSeed() dans setup() une seule fois si possible
  randomSeed(analogRead(A0));
  for (int i = 0; i < 4; i++) {
    code[i] = random(1, 5); // 1..4
  }
  afficherCode(); // Affiche le code généré (ou l'indice pour debug)

  pos_code = 0;
  isCodeCorrect = true;

  // Boucle d'attente de l'entrée du code
  while (pos_code < 4 && isCodeCorrect) {
    bool buttonPressed = false;

    for (int i = 0; i < 4; i++) {
      int val = digitalRead(button[i]);

      // DEBUG: afficher l'état du bouton (décommenter si besoin)
      // Serial.print("btn "); Serial.print(i); Serial.print(" = "); Serial.println(val);

      // Détecter pression selon wiring ; j'assume INPUT_PULLUP -> pression = LOW
      if (val == LOW) {
        delay(20); // debounce initial (20ms)
        // attendre petitement et relire pour confirmer
        if (digitalRead(button[i]) != LOW) continue;

        buttonPressed = true;

        // Comparaison : i correspond à bouton 0..3, code stocke 1..4
        if ((i + 1) == code[pos_code]) {
          // Allumer LED rouge correspondante (indicateur de bonne position)
          digitalWrite(LedRouge[pos_code], HIGH);
          pos_code++;
          Serial.print("Code correct à la position ");
          Serial.println(pos_code);

          // attendre que l'utilisateur relâche le bouton pour éviter double détection
          while (digitalRead(button[i]) == LOW) {
            delay(10);
          }
          delay(50); // petite marge après le relâchement
        } else {
          isCodeCorrect = false;
          afficherErreur();
          return;
        }
      }
    }

    if (!buttonPressed) {
      delay(30); // pause CPU-friendly quand rien n'est pressé
    }
  }

  if (pos_code == 4 && isCodeCorrect) {
    Serial.println("Code correct !");
    MaRight = true;
    digitalWrite(LedVerte, HIGH);
    delay(1000);
    resetSystem();
  }
}


// Fonction MA3 - Vérification de l'œil
void MA3() {
  // Vider tout résidu dans le buffer série
  while (Serial.available() > 0) {
      Serial.read(); // Vider le buffer
  }

  Serial.println("Vérification de l'œil. Entrez 'true' si l'œil est reconnu.");
  while (Serial.available() == 0) {}

  retinien = Serial.readStringUntil('\n');  // Lire la réponse de l'utilisateur
  retinien.trim();  // Supprimer les espaces ou nouvelles lignes superflus

  if (retinien.equalsIgnoreCase("true")) {
    Serial.println("Œil reconnu !");
    MaRight = true;
  } else {
    Serial.println("Œil non reconnu.");
    afficherErreur();
  }
}


// Fonction MA4 - Vérification de l'empreinte digitale
void MA4() {
  // Vider tout résidu dans le buffer série
  while (Serial.available() > 0) {
      Serial.read(); // Vider le buffer
  }

  Serial.println("Vérification de l'empreinte digitale. Entrez 'true' si l'empreinte est reconnue.");
  while (Serial.available() == 0) {}

  digital = Serial.readStringUntil('\n');  // Lire la réponse de l'utilisateur
  digital.trim();  // Supprimer les espaces ou nouvelles lignes superflus

  if (digital.equalsIgnoreCase("true")) {
    Serial.println("Empreinte reconnue !");
    MaRight = true;
  } else {
    Serial.println("Empreinte non reconnue.");
    afficherErreur();
  }
}


// Fonction MA5Basique - Vérification d'identité par carte ID
void MA5Basique() {
    Serial.println("Bienvenue dans MA5Basique.");
  Serial.println("Entrez le nom de l'agent (A, B, C, etc.) :");

  while (Serial.available() == 0) {}
  String inputName = Serial.readStringUntil('\n');
  inputName.trim();

  bool found = false;

  for (int i = 0; i < agentCount; i++) {
    if (inputName.equalsIgnoreCase(agents[i].name)) {
      found = true;

      Serial.print("Code associe à l'agent ");
      Serial.print(agents[i].name);
      Serial.print(" : ");
      Serial.println(agents[i].publicKey);

      Serial.println("Entrez votre numero de carte ID :");

      while (Serial.available() == 0) {}
      unsigned long inputID = Serial.parseInt();

      if (inputID == agents[i].publicKey) {
        MaRight = true;
        Serial.println("Identification réussie. Accès autorisé.");
      } else {
        Serial.println("Erreur : Numéro de carte ID incorrect. Accès refusé.");
        afficherErreur();
      }
    }
  }

  if (!found) {
    Serial.println("Erreur : Agent non trouvé.");
    afficherErreur();
  }
}

// Fonction MA5Avancee - Authentification par cryptographie
void MA5Avancee() {
  Serial.println("Bienvenue dans MA5. Authentification par cryptographie.");

  Serial.println("Entrez le nom de l'agent A a Q :");

  while (Serial.available() == 0) {}
  String input = Serial.readStringUntil('\n');
  input.trim();

  bool found = false;
  unsigned long M, C;

  for (int i = 0; i < agentCount; i++) {
    if (input.equalsIgnoreCase(agents[i].name)) {
      found = true;
      Serial.print("Authentification de l'agent ");
      Serial.println(agents[i].name);

      M = random(1, MOD);
      Serial.print("Message généré M : ");
      Serial.println(M);

      C = modExp(M, agents[i].publicKey, MOD);
      Serial.print("Message chiffré C : ");
      Serial.println(C);

      Serial.println("Entrez le message déchiffre (M') pour C :");

      while (Serial.available() == 0) {}
      unsigned long M_prime = Serial.parseInt();
      Serial.print("Message reçu M' : ");
      Serial.println(M_prime);

      if (M == M_prime) {
        MaRight = true;
        Serial.println("Authentification réussie !");
      } else {
        Serial.println("Authentification échouée.");
        afficherErreur();
      }
    }
  }

  if (!found) {
    Serial.println("Agent non trouvé.");
    afficherErreur();
  }
}

void afficherErreur() {
  Serial.println("Erreur de code Incorrect");                 // Affiche un message d'erreur
  for (int j = 0; j < 3; j++) {                       // Répète 3 fois le clignotement des LEDs rouges
    for (int k = 0; k < 4; k++) {
      digitalWrite(LedRouge[k], HIGH);              // Allume toutes les LEDs rouges
    }
    delay(300);                                       // Pause de 300ms
    for (int k = 0; k < 4; k++) {
      digitalWrite(LedRouge[k], LOW);               // Éteint toutes les LEDs rouges
    }
    delay(300);                                       // Pause de 300ms avant le prochain clignotement
  }
}

void resetSystem() {
  Serial.println("Réinitialisation du système");
  // Réinitialiser les états des LEDs et variables si nécessaire
  digitalWrite(LedVerte, LOW);
  for (int i = 0; i < 4; i++) {
    digitalWrite(LedRouge[i], LOW);
  }
}

void afficherCode() {
  for (int i = 0; i < 4; i++) {
    Serial.print(code[i]);
    Serial.print(" ");
  }
  Serial.println();
}
