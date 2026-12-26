// ---- Einbindung der Standardbibliothek ----

#include <iostream> // Wird benötigt für die Ein- und Ausgabe von Daten, sowie für die Arbeit mit Dateien
#include <fstream> // Wird benötigt für die Ein- und Ausgabe von Daten, sowie für die Arbeit mit Dateien
#include <string> // Wird benötigt für die Ein- und Ausgabe von Daten, sowie für die Arbeit mit Dateien
#include <vector> // Wird benötigt für die Speicherung der Bytes in einem Vektor
#include <iomanip> // Wird benötigt für die HEX Darstellung
#include <bitset> // Wird benötigt für die BIN Darstellung
#include <filesystem> // Wird benötigt für die Arbeit mit Dateien und Verzeichnissen
#include <system_error>

// Verwendung des Standard-Namensraums

using namespace std;

// ---- Modul 1 : Dateioperationen ----

bool dateiOeffnen(vector<unsigned char>& dateiInhalt) // In diesem Bereich wird die Funktion dateiOeffnen ausgeführt
{
	cout << "Du hast Datei oeffnen ausgewaehlt!\n";
	string dateiPfad;
	ifstream file;
	do
	{
		cout << "Bitte Dateipfad und Dateinamen eingeben: \n";
		cout << "(X) Abbrechen\n";
		getline(cin >> ws, dateiPfad);
		if (dateiPfad == "X")
		{
			return false;
		}
		file.open(dateiPfad, ios::binary); // Datei wird im Binärmodus geöffnet
		if (file.is_open() == false)
		{
			cout << "Datei konnte nicht geoeffnet werden!\n";
		}
	} while (file.is_open() == false);
	cout << "Datei erfolgreich geoeffnet!\n";
	dateiInhalt.clear();
	char zeichen;
	while (file.get(zeichen))
	{
		dateiInhalt.push_back(static_cast<unsigned char>(zeichen));
	}
	cout << "\nAnzahl eingelesener Bytes: " << dateiInhalt.size() << "\n";
	return true;
}

// ---- Modul 2 : Dateiinhalt anzeigen ----

void Dateiinhaltanzeigen(const vector<unsigned char>& dateiInhalt) // In diesem Bereich wird die Funktion Dateiinhaltanzeigen ausgeführt
{
	cout << "Du hast Dateiinhalt anzeigen ausgewaehlt!\n";
	cout << "Anzahl vorhandener Bytes: " << dateiInhalt.size() << "\n"; // Anzahl der Bytes wird ausgegeben

	cout << "Pos.\tHEX\tBIN\t\tCHAR\n"; // Überschrift für die Ausgabe der Dateiinhaltanzeige
	for (size_t i = 0; i < dateiInhalt.size(); ++i)
	{
		cout << dec << i << "\t"; // Position des Bytes wird ausgegeben
		cout << hex << uppercase << setw(2) << setfill('0') << static_cast<int>(dateiInhalt[i]) << setfill(' ') << "\t"; // HEX Wert des Bytes wird ausgegeben; wird benötigt damit die HEX Zahl immer 2-stellig ist, auch wenn sie kleiner als 16 ist.
		cout << dec;
		cout << bitset <8>(dateiInhalt[i]) << "\t";// Setzt die Ausgabe wieder auf Dezimal zurück, damit die Position wieder korrekt ausgegeben wird
		if (dateiInhalt[i] >= 32 && dateiInhalt[i] <= 126)
		{
			cout << static_cast<char>(dateiInhalt[i]) << "\n";
		}
		else
		{
			cout << "." << "\n";
		}
	}
}

// ---- Modul 3 : Wert bearbeiten ----

bool Wertbearbeiten(vector<unsigned char>& dateiInhalt, bool& dateiBearbeitet) // In diesem Bereich wird die Funktion Wertbearbeiten ausgeführt
{
	cout << "Du hast Wert bearbeiten ausgewaehlt!\n"; // Anzahl der Bytes wird ausgegeben
	cout << "Anzahl vorhandener Bytes: " << dateiInhalt.size() << "\n"; // Anzahl der Bytes wird ausgegeben

	if (dateiInhalt.empty())
	{
		cout << "Datei ist leer! Keine Bytes zum Bearbeiten vorhanden!\n";
		return false;
	}

	int position; // Position des Bytes, das bearbeitet werden soll
	string neuerWert; // Neuer Wert, der an der Position des Bytes gespeichert werden soll
	string weiterPosition; // Variable, die überprüft, ob der Benutzer weitere Positionen bearbeiten möchte
	char format; // Variable, die überprüft, in welchem Format der Benutzer den Wert bearbeiten möchte (HEX, BIN oder CHAR)
	string formatEingabe;
	do
	{
		do
		{
			cout << "Welche Position moechtest du bearbeiten?\n";
			cin >> position;
			if (cin.fail()) // Überprüfung, ob die Eingabe eine Zahl ist
			{
				cin.clear(); // Setzt den Fehlerstatus zurück
				cin.ignore(1000, '\n'); // Ignoriert die fehlerhafte Eingabe
				position = -1; // Setzt die Position auf -1, damit die Überprüfung fehlschlägt
				cout << "Bitte eine gueltige Zahl eingeben!\n";
			}
			else if (position < 0 || static_cast<size_t>(position) >= dateiInhalt.size()) // Überprüfung, ob die eingegebene Position gültig ist
			{
				cout << "Ungueltige Position!\n";
			}
		} while (position < 0 || static_cast<size_t>(position) >= dateiInhalt.size());

		cout << "Aktueller Wert:" << static_cast<char>(dateiInhalt[position]) << "\n";
		cout << "\nIn welchem Format moechtest du den Wert bearbeiten?\n";
		cout << "(1) HEX\n";
		cout << "(2) BIN\n";
		cout << "(3) CHAR\n";
		getline(cin >> ws, formatEingabe);
		if (formatEingabe != "1" && formatEingabe != "2" && formatEingabe != "3")
		{
			cout << "Falsche Eingabe! Bitte 1, 2 oder 3 waehlen!\n";
			return false;
		}
		format = formatEingabe[0];

		switch (format)
		{
		case '1':
			cout << "Du hast HEX ausgewaehlt!\n";
			do
			{
				cout << "Bitte neuen HEX-Wert eingeben:\n";
				getline(cin, neuerWert);
				if (neuerWert.size() != 2 ||
					neuerWert.find_first_not_of("0123456789ABCDEFabcdef") != string::npos)
				{
					cout << "Bitte einen gueltigen HEX-Wert eingeben!\n";
				}
			} while (neuerWert.size() != 2 || neuerWert.find_first_not_of("0123456789ABCDEFabcdef") != string::npos);
			dateiInhalt[position] = static_cast<unsigned char>(stoi(neuerWert, nullptr, 16));
			break;
		case '2':
			cout << "Du hast BIN ausgewaehlt!\n";
			do
			{
				cout << "Bitte neuen BIN-Wert eingeben:\n";
				getline(cin, neuerWert);
				if (neuerWert.size() != 8 || neuerWert.find_first_not_of("01") != string::npos)
				{
					cout << "Bitte einen gueltigen BIN-Wert eingeben!\n";
				}
			} while (neuerWert.size() != 8 || neuerWert.find_first_not_of("01") != string::npos);
			dateiInhalt[position] = static_cast<unsigned char>(stoi(neuerWert, nullptr, 2));
			break;
		case '3':
			cout << "Du hast CHAR ausgewaehlt!\n";
			do
			{
				cout << "Bitte neuen CHAR-Wert eingeben:\n";
				getline(cin, neuerWert);
				if (neuerWert.size() != 1)
				{
					cout << "Bitte nur ein Zeichen eingeben!\n";
				}
			} while (neuerWert.size() != 1);
			dateiInhalt[position] = static_cast<unsigned char>(neuerWert[0]);
			break;

		default:
			cout << "Falsche Eingabe!\n";
			return false;
		}
		dateiBearbeitet = true; // Datei wurde bearbeitet
		cout << "Wert erfolgreich bearbeitet!\n";
		Dateiinhaltanzeigen(dateiInhalt);
		do
		{
			cout << "\nWeitere Position bearbeiten?\n";
			cout << "(J)Ja\n";
			cout << "(N) Nein\n";
			getline(cin, weiterPosition);
			if (weiterPosition != "J" && weiterPosition != "N")
			{
				cout << "Falsche Eingabe! Bitte J oder N waehlen!\n";
			}
		} while (weiterPosition != "J" && weiterPosition != "N");
	} while (weiterPosition == "J");

	return weiterPosition == "N";

}

// ---- Modul 4 : Datei speichern ----

void Dateispeichern(const vector<unsigned char>& dateiInhalt, bool& dateiBearbeitet)
{
	cout << "Du hast Datei speichern ausgewaehlt!\n";
	string speichern;
	do
	{
		cout << "\n Moechtest du die Datei speichern?\n";
		cout << "(J) Ja\n";
		cout << "(N) Nein\n";
		getline(cin >> ws, speichern);
		if (speichern != "J" && speichern != "N")
		{
			cout << "Falsche Eingabe! Bitte J oder N waehlen!\n";
		}
	} while (speichern != "J" && speichern != "N");
	if (speichern == "N")
	{
		cout << "Speichervorgang abgebrochen!\n";
		return;
	}
	string speicherPfad;
	cout << "Bitte Speicherpfad und Dateinamen eingeben:\n";
	cout << "(X) Abbrechen\n";
	getline(cin >> ws, speicherPfad);
	if (speicherPfad == "X")
	{
		cout << "Speichervorgang abgebrochen!\n";
		return;
	}
	error_code fehler;
	bool dateiExistiert = filesystem::exists(speicherPfad, fehler);
	if (fehler)
	{
		cout << "Speicherpfad konnte nicht geprueft werden!\n";
		return;
	}
	if (dateiExistiert)
	{
		string ueberschreiben;
		do
		{
			cout << "Datei existiert bereits! Ueberschreiben?\n";
			cout << "(J) Ja\n";
			cout << "(N) Nein\n";
			getline(cin >> ws, ueberschreiben);
			if (ueberschreiben != "J" && ueberschreiben != "N")
			{
				cout << "Falsche Eingabe! Bitte J oder N waehlen!\n";
			}
		} while (ueberschreiben != "J" && ueberschreiben != "N");
		if (ueberschreiben == "N")
		{
			cout << "Speichervorgang abgebrochen!\n";
			return;
		}
	}
	ofstream file(speicherPfad, ios::binary);
	if (file.is_open())
	{
		for (size_t i = 0; i < dateiInhalt.size(); ++i)
		{
			file.put(static_cast<char>(dateiInhalt[i]));
		}
		file.close();
		if (file.fail())
		{
			cout << "Fehler beim Speichern!\n";
		}
		else
		{
			cout << "Datei erfolgreich gespeichert!\n";
			dateiBearbeitet = false; // Datei wurde gespeichert, daher wird die Variable auf false gesetzt
		}
	}
	else
	{
		cout << "Datei konnte nicht gespeichert werden!\n";
	}
}

// ---- Modul 5 : Menü ----

void menu()
{// In diesem Bereich wird die Menü Auswahl gemacht und die Funktionen aufgerufen
	char input;
	string menueEingabe;
	bool dateiGeladen = false;
	bool dateiBearbeitet = false;

	vector<unsigned char> dateiInhalt;
	do
	{
		cout << "Waehle einen Modus:\n\n";
		if (dateiBearbeitet == true)
		{
			cout << "ACHTUNG: Ungespeicherte Aenderungen vorhanden!\n\n";
		}
		cout << "(1) Datei Oeffnen\n";
		cout << "(2) Dateiinhalt anzeigen\n";
		cout << "(3) Wert bearbeiten\n";
		cout << "(4) Datei speichern\n";
		cout << "(X) Beenden\n\n";
		getline(cin >> ws, menueEingabe);
		if (menueEingabe.size() != 1)
		{
			cout << "Falsche Eingabe! Bitte nur ein Zeichen eingeben!\n";
			input = '0';
			continue;
		}
		input = menueEingabe[0];
		cout << "\n";
		switch (input)
		{
		case'1':
			if (dateiBearbeitet == true)
			{
				cout << "Es sind noch ungespeicherte Aenderungen vorhanden!\n";
				Dateispeichern(dateiInhalt, dateiBearbeitet);
				if (dateiBearbeitet == true)
				{
					cout << "Bitte zuerst die Aenderungen speichern!\n";
					break;
				}
			}
			if (dateiOeffnen(dateiInhalt) == true)
			{
				dateiGeladen = true;
				dateiBearbeitet = false;
				cout << "Gespeicherte Bytes: " << dateiInhalt.size() << "\n";
			}
			break;
		case'2':
			// Es wird überprüft, ob eine Datei geladen wurde, bevor der Inhalt angezeigt wird
			if (dateiGeladen == false)
			{
				cout << "Bitte zuerst eine Datei oeffnen!\n";
			}
			else
			{
				Dateiinhaltanzeigen(dateiInhalt);
			}
			break;
		case'3':
			// Es wird überprüft, ob eine Datei geladen wurde, bevor der Wert bearbeitet wird
			if (dateiGeladen == false)
			{
				cout << "Bitte zuerst eine Datei oeffnen!\n";
			}
			else
			{
				if (Wertbearbeiten(dateiInhalt, dateiBearbeitet) == true)
				{
					Dateispeichern(dateiInhalt, dateiBearbeitet);
				}
			}
			break;
		case'4':
			if (dateiGeladen == false)
			{
				cout << "Bitte zuerst eine Datei oeffnen!\n";
			}
			else
			{
				Dateispeichern(dateiInhalt, dateiBearbeitet);
			}
			break;
		case'X':
			if (dateiBearbeitet == true)
			{
				cout << "Es sind noch ungespeicherte Aenderungen vorhanden!\n";
				Dateispeichern(dateiInhalt, dateiBearbeitet);
			}
			if (dateiBearbeitet == true)
			{
				string beenden;
				do
				{
					cout << "Moechtest du das Programm wirklich beenden?\n";
					cout << "(J) Ja\n";
					cout << "(N) Nein\n";
					getline(cin >> ws, beenden);
					if (beenden != "J" && beenden != "N")
					{
						cout << "Falsche Eingabe! Bitte J oder N waehlen!\n";
					}
				} while (beenden != "J" && beenden != "N");
				if (beenden == "N")
				{
					input = '0';
					break;
				}
			}
			break;
		default:
			cout << "Falsche Eingabe!\nBitte eine Zahl zwischen 1 und 4 eingeben oder X um das Programm zu beenden:\n";
			break;
		}
	} while (input != 'X'); // Das Programm wird beendet, wenn der Benutzer 'X' eingibt
}

// ---- Programm starten ----

int main()
{
	menu();

	return 0;
}

