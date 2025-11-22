#include <iostream>
#include <fstream>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

using namespace std;

struct Citoyen
{
    char prenom[20];
    char nom[20];
    char nationalite[20];
    int age;
    char code[10];
};

struct Citoyen info;

class MesCitoyens
{
public:
    void saisie()
    {
        char choix;
        fstream fichier("citoyen.dat", ios::in | ios::out);
        do
        {
            system("cls");
            cout << "\nEntrer le prenom :";
            cin >> info.prenom;
            cout << "\nEntrer le nom	:";
            cin >> info.nom;
            cout << "\nEntrer la nationalite :";
            cin >> info.nationalite;

            cout << "\nEntrer l'age :";
            cin >> info.age;
            cout << "\nEntrer le code :";
            cin >> info.code;

            fichier.seekp(0, ios::end);
            fichier.write((char *)&info, sizeof(info));
            cout << "\nVoulez-vous continuer (o/n)";
            choix = getch();
        } while ((choix != 'n') && (choix != 'N'));
        fichier.close();
    }

    void gotoxy(int x, int y)
    {
        COORD point;
        point.X = x;
        point.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), point);
    }

    void affichage()
    {
        fstream fichier("citoyen.dat", ios::in);
        system("cls");
        do
        {
            if (fichier.read((char *)&info, sizeof(info)))
                cout << "\n"
                     << info.prenom << "," << info.nom << "," << info.nationalite
                     << "," << info.age << "," << info.code;
        } while (!fichier.eof());
        fichier.close();
        getch();
    }

    void affichage1()
    {
        system("cls");
        int ligne;
        gotoxy(51, 1);
        cout << "Liste des Citoyens";

        ligne = 3;
        fstream fichier("citoyen.dat", ios::in);
        system("cls");
        gotoxy(1, 1);
        cout << "Prenoms	Noms	Nationalite Ages	Codes";

        do
        {
            if (fichier.read((char *)&info, sizeof(info)))
            {
                gotoxy(1, ligne);
                cout << info.prenom;
                gotoxy(30, ligne);
                cout << info.nom;
                gotoxy(55, ligne);
                cout << info.nationalite;
                gotoxy(70, ligne);
                cout << info.age;
                gotoxy(80, ligne);
                cout << info.code;
                ligne += 1;
            }

            if (ligne == 20)
            {
                gotoxy(1, 22);
                cout << "\nPresser une touche pour continuer";
                getch();
                ligne = 3;
                system("cls");
            }
        } while (!fichier.eof());
        fichier.close();
        getch();
    }

    void recherche()
    {
        char vcode[10];

        int trouver;
        system("cls");
        fstream fichier("citoyen.dat", ios::in);
        trouver = 0;
        cout << "\nEntrer le code :";
        cin >> vcode;
        do
        {
            if (fichier.read((char *)&info, sizeof(info)))
            {
                if (strcmp(info.code, vcode) == 0)
                {
                    trouver = 1;
                    cout << "Voici l'information";
                    cout << "\nPrenom		:" << info.prenom;
                    cout << "\nNom	:" << info.nom;
                    cout << "\nNationalite :" << info.nationalite;
                    cout << "\nAge	:" << info.age;
                    cout << "\nCode	:" << info.code;
                    getch();
                    break;
                }
            }
        } while (!fichier.eof());
        if (!trouver)
            cout << "\nPersonne introuvable...";
        getch();
    }

    void suppression()
    {
        char vcode[10];
        char choix;
        int trouver = 0;
        system("cls");
        cout << "\nEntrer le code :";

        cin >> vcode;
        Citoyen info;
        fstream fichier("citoyen.dat", ios::in);
        fstream fichier2("citoyen.bak", ios::app);
        fichier2.close();
        fstream fichier1("citoyen.bak", ios::out | ios::in);

        do
        {
            if (fichier.read((char *)&info, sizeof(info)))
            {
                if (strcmp(info.code, vcode) == 0)
                {
                    trouver = 1;
                    cout << "\nPrenom		:" << info.prenom;
                    cout << "\nNom	:" << info.nom;
                    cout << "\nNationalite :" << info.nationalite;
                    cout << "\nAge	:" << info.age;
                    cout << "\nCode	:" << info.code;

                    cout << "\nVoulez-vous le supprimer o/n ?";
                    choix = getch();
                    if ((choix == 'o') || (choix == 'O'))
                    {
                    }
                    else
                    {
                        fichier1.write((char *)&info, sizeof(info));
                    }
                }
                else
                {
                    fichier1.write((char *)&info, sizeof(info));
                }
            }
        } while (!fichier.eof());
        fichier.close();

        fichier1.close();

        remove("citoyen.dat");
        rename("citoyen.bak", "citoyen.dat");

        if (!trouver)
            cout << "\nPersonne introuvable";
        else
            cout << "\nSuppression reussie";
        getch();
    }

    void creerfichier()
    {
        // Tentative d'ouverture du fichier en lecture pour vérifier son existence
        fstream fichier("citoyen.dat", ios::in);

        if (fichier.is_open()) {
            // Le fichier existe déjà
            cout << "Le fichier 'citoyen.dat' existe déjà." << endl;
            fichier.close();
        } else {
            // Le fichier n'existe pas, le créer
            cout << "Le fichier 'citoyen.dat' n'existe pas, création en cours..." << endl;
            fichier.open("citoyen.dat", ios::app); // ios::app crée le fichier s'il n'existe pas
            if (fichier) {
                cout << "Fichier 'citoyen.dat' créé avec succès." << endl;
            } else {
                cerr << "Erreur lors de la création du fichier 'citoyen.dat'." << endl;
            }
            fichier.close();
        }
    }


    void modification()
    {
        char xprenom[20];
        char xnom[20];
        char xnationalite[20];
        char xage[10];
        char xphone[15];

        char vcode[10];
        char choix;
        int trouver = 0;
        int vage;
        system("cls");
        cout << "\nEntrer le code :";
        cin >> vcode;
        Citoyen info;
        fstream fichier("citoyen.dat", ios::in | ios::out);

        do
        {
            if (fichier.read((char *)&info, sizeof(info)))
            {
                if (strcmp(info.code, vcode) == 0)
                {
                    trouver = 1;
                    cout << "\nPrenom		:" << info.prenom;
                    cout << "\nNom	:" << info.nom;
                    cout << "\nNationalite :" << info.nationalite;
                    cout << "\nAge	:" << info.age;
                    cout << "\nCode	:" << info.code;

                    cout << "\nVoulez-vous le modifier o/n ?";
                    choix = getch();
                    if ((choix == 'o') || (choix == 'O'))
                    {
                        cout << "\nNouveau Prenom :";
                        gets(xprenom);
                        if (strlen(xprenom) != 0)
                            strcpy(info.prenom, xprenom);
                        cout << "\nNouveau Nom	:";
                        gets(xnom);
                        if (strlen(xnom) != 0)
                            strcpy(info.nom, xnom);

                        cout << "\nNouvel Nationalite :";
                        gets(xnationalite);
                        if (strlen(xnationalite) != 0)
                            strcpy(info.nationalite, xnationalite);

                        cout << "\nNouvel age :";
                        gets(xage);
                        if (strlen(xage) != 0)
                            info.age = atoi(xage);

                        fichier.seekp(-76, ios::cur);
                        fichier.write((char *)&info, sizeof(info));
                        break;
                    }
                }
            }
        } while (!fichier.eof());
        fichier.close();

        if (!trouver)
            cout << "\nPersonne introuvable";
        else
            cout << "\nModification reussie";
        getch();
    }

    void menu()
    {
        char choix;
        do
        {
            system("cls");
            gotoxy(33, 1);
            cout << "MENU PRINCIPAL";
            gotoxy(30, 3);
            cout << "1 - Saisie des donnees";
            gotoxy(30, 5);
            cout << "2 - Affichage des donnees";
            gotoxy(30, 7);
            cout << "3 - Recherche d'un citoyen";
            gotoxy(30, 9);
            cout << "4 - Suppression d'un citoyen";
            gotoxy(30, 11);
            cout << "5 - Modification d'un citoyen";
            gotoxy(30, 13);
            cout << "0 - Quitte le programme";
            gotoxy(30, 15);
            cout << "Faites votre choix s'il vous plait :";

            choix = getch();

            switch (choix)
            {
            case '1':
                saisie();
                break;
            case '2':
                affichage1();
                break;
            case '3':
                recherche();
                break;
            case '4':
                suppression();
                break;
            case '5':
                modification();
                break;
            case '0':
                exit(1);
                break;
            default:
            {
                gotoxy(1, 22);
                cout << "Mauvais choix, presser une touche pour continuer";
                getch();
            }
            }
        } while (choix != '0');
    }
};
int main()
{
    MesCitoyens x;
    x.creerfichier();
    // x.saisie();
    // x.affichage1();
    // x.affichage1();
    // x.recherche();
    // x.suppression();
    // x.recherche();
    // x.modification(); 
    x.menu();
    return 0;
}
