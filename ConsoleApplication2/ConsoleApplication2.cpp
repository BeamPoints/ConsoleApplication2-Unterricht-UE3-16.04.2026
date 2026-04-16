// ConsoleApplication2.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
//
#include <iostream>
#include <string.h>
#include <thread>
#include "Memory.cpp"

int* intpointer = nullptr;

void func()
{
	while (true)
	{
		std::cout << *intpointer << std::endl;
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
}

void func2()
{
	int local_value = 0;
	while (true)
	{
		local_value++;
		intpointer = &local_value;
		std::this_thread::sleep_for(std::chrono::milliseconds(5));
		static_cast<int*>(std::malloc(sizeof(local_value)));
	}
}

int main()
{
    std::cout << "Hello World!\n";

	int localeZahl = 666;

	intpointer = static_cast<int*>(std::malloc(sizeof(localeZahl)));

	intpointer = &localeZahl;	


	// BEVOR MALLOC

	Memory Mallocator;

	static std::string* zweite_nachricht = Mallocator.alloc<std::string>("Hallo Welt ich bin sauer!");
	static std::string* dritte_nachricht = Mallocator.alloc<std::string>("irgendwas");
	int nummer = 42;
	int* zahl = Mallocator.alloc<int>(5);

	std::cout << *zweite_nachricht << std::endl;
	std::cout << "Laenge der Nachricht: " << zweite_nachricht->size() << std::endl;
	std::cout << "Adresse vom zweiten String: " << static_cast<void*>(zweite_nachricht) << std::endl;
	std::cout << "Adresse vom dritter String: " << static_cast<void*>(dritte_nachricht) << std::endl;
	std::cout << "groesse des zweiten Strings: " << sizeof(*zweite_nachricht) << " |  Zahl :" << *zahl << " Locale nummer -> "<< nummer << std::endl;
	std::cout << "int : " << localeZahl << " wird zu " << static_cast<int*>(intpointer) << "  wo ist meine zahl  " << *intpointer << std::endl;

	localeZahl++;
	intpointer = &localeZahl;

	std::cout << static_cast<int*>(intpointer) << "  pointer + 1  " << *intpointer << std::endl;

	std::thread t1(func);
	std::thread t2(func2);

	Mallocator.free(zweite_nachricht);

	return 0;

}

// 2425509469712
// 2425509468816

// Programm ausführen: STRG+F5 oder Menüeintrag "Debuggen" > "Starten ohne Debuggen starten"
// Programm debuggen: F5 oder "Debuggen" > Menü "Debuggen starten"

// Tipps für den Einstieg: 
//   1. Verwenden Sie das Projektmappen-Explorer-Fenster zum Hinzufügen/Verwalten von Dateien.
//   2. Verwenden Sie das Team Explorer-Fenster zum Herstellen einer Verbindung mit der Quellcodeverwaltung.
//   3. Verwenden Sie das Ausgabefenster, um die Buildausgabe und andere Nachrichten anzuzeigen.
//   4. Verwenden Sie das Fenster "Fehlerliste", um Fehler anzuzeigen.
//   5. Wechseln Sie zu "Projekt" > "Neues Element hinzufügen", um neue Codedateien zu erstellen, bzw. zu "Projekt" > "Vorhandenes Element hinzufügen", um dem Projekt vorhandene Codedateien hinzuzufügen.
//   6. Um dieses Projekt später erneut zu öffnen, wechseln Sie zu "Datei" > "Öffnen" > "Projekt", und wählen Sie die SLN-Datei aus.
