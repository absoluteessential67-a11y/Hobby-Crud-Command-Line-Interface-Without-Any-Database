#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Hobby {
    string Id;
    string Name;
};

void ClearScreen() {
    system("cls");
}

void PauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

void ShowMenu() {
    cout << "===========================" << endl;
    cout << "     HOBBY MANAGEMENT      " << endl;
    cout << "===========================" << endl;
    cout << "1. Add Hobby" << endl;
    cout << "2. View All Hobbies" << endl;
    cout << "3. Update Hobby" << endl;
    cout << "4. Delete Hobby" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

void AddHobby(Hobby hobbies[], int& HobbyCount, int& IdCounter) {
    // Check dulu apakah array penuh sebelum mengakses elemennya
    if (HobbyCount >= 100) {
        cout << "Hobby list is full!" << endl;
        return;
    }

    cout << "Enter hobby name: ";
    getline(cin, hobbies[HobbyCount].Name);
    hobbies[HobbyCount].Id = to_string(IdCounter);
    
    HobbyCount++;
    IdCounter++; // Increment ID untuk item berikutnya
    cout << "Hobby added successfully!" << endl;
}

void ViewAllHobbies(const Hobby hobbies[], int HobbyCount) {
    if (HobbyCount == 0) {
        cout << "No hobbies found" << endl;
        return;
    }

    for (int i = 0; i < HobbyCount; i++) {
        cout << "Id  : " << hobbies[i].Id << endl;
        cout << "Name: " << hobbies[i].Name << endl;
        cout << "----------------" << endl;
    }
}

void UpdateHobby(Hobby hobbies[], int HobbyCount) {
    if (HobbyCount == 0) {
        cout << "No hobbies to update!" << endl;
        return;
    }

    cout << "Enter hobby id to update: ";
    string id;
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear newline dari cin

    for (int i = 0; i < HobbyCount; i++) {
        if (hobbies[i].Id == id) {
            cout << "Enter new hobby name: ";
            getline(cin, hobbies[i].Name);
            cout << "Hobby updated successfully!" << endl;
            return;
        }
    }
    cout << "Hobby not found!" << endl;
}

void DeleteHobby(Hobby hobbies[], int& HobbyCount) {
    if (HobbyCount == 0) {
        cout << "No hobbies to delete!" << endl;
        return;
    }

    cout << "Enter hobby id to delete: ";
    string id;
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear newline dari cin

    for (int i = 0; i < HobbyCount; i++) {
        if (hobbies[i].Id == id) {
            for (int j = i; j < HobbyCount - 1; j++) {
                hobbies[j] = hobbies[j + 1];
            }
            HobbyCount--;
            cout << "Hobby deleted successfully!" << endl;
            return;
        }
    }
    cout << "Hobby not found!" << endl;
}

int main() {
    Hobby hobbies[100];
    int HobbyCount = 0;
    int IdCounter = 1;
    int choice = 0;

    while (true) {
        ClearScreen();
        ShowMenu();

        if (!(cin >> choice)) {
            // Penanganan input jika user memasukkan non-angka
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Bersihkan buffer sisa Enter setelah memilih angka menu
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ClearScreen(); // Jalankan ClearScreen sebelum memproses aksi menu

        switch (choice) {
            case 1:
                AddHobby(hobbies, HobbyCount, IdCounter);
                break;
            case 2:
                ViewAllHobbies(hobbies, HobbyCount);
                break;
            case 3:
                UpdateHobby(hobbies, HobbyCount);
                break;
            case 4:
                DeleteHobby(hobbies, HobbyCount);
                break;
            case 5:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please select 1-5." << endl;
                break;
        }

        PauseScreen(); // Tahan layar agar pesan sukses/error/list bisa terbaca dulu
    }

    return 0;
}