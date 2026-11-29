// Assignment#10 - Abdul Jalil Amiri
// Noah's Ark Inventory


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>
#include <cstdio>
using namespace std;

// Each Animal object stores information about one animal.
class Animal
{
private:
    string species;
    string group;
    string gender;
    int age;
    int health;
    int hunger; // 0% = not hungry, 100% = starving
    bool sick;

public:
    Animal(string s, string g, string sex, int monthsOld = 0,
           int startingHealth = 100, bool isSick = false,
           int startingHunger = 0)
    {
        species = s;
        group = g;
        gender = sex;
        age = monthsOld;
        health = startingHealth;
        hunger = startingHunger;
        sick = isSick;
    }

    // Getters keep the animal's information private.
    string getSpecies() const { return species; }
    string getGroup() const { return group; }
    string getGender() const { return gender; }
    int getAge() const { return age; }
    int getHealth() const { return health; }
    int getHunger() const { return hunger; }
    bool needsFood() const { return hunger >= 50; }
    bool isSick() const { return sick; }

    void ageOneMonth() { age++; }

    int birthInterval() const
    {
        if (group == "mammal") return 12;
        if (group == "fish") return 6;
        return 9; // birds
    }

    bool readyToGiveBirth() const
    {
        return gender == "female" && age > 0 && age % birthInterval() == 0;
    }

    // Added feature: an animal may become sick.
    void becomeSick()
    {
        sick = true;
        health = max(0, health - 20);
    }

    // Sick animals lose health each month until treated.
    void sufferIllness()
    {
        if (sick)
            health = max(0, health - 15);
    }

    // Hunger rises each month; serious hunger eventually lowers health.
    void growHungry()
    {
        hunger = min(100, hunger + 10);
        if (hunger >= 80)
            health = max(0, health - 10);
    }

    // Food reduces hunger and restores some health; it does not cure illness.
    void feed()
    {
        hunger = max(0, hunger - 70);
        health = min(100, health + 20);
    }

    // Medicine cures sickness and restores more health.
    void treat()
    {
        sick = false;
        health = min(100, health + 40);
    }

    void displayInfo(int number) const
    {
        cout << "Animal #" << number << ": " << gender << " " << species
             << ", " << age << " month" << (age == 1 ? "" : "s")
             << " old | Health: " << health << "/100 (" << health << "%)"
             << " | Hunger: " << hunger << "/100 (" << hunger << "%) | ";

        if (sick) cout << "SICK ";
        if (needsFood()) cout << "NEEDS FOOD ";
        if (!sick && !needsFood() && health > 40) cout << "OK";
        if (health <= 40) cout << "LOW HEALTH";
        cout << "\n";
    }
};

// The Ark class manages the animals and all game actions.
class Ark
{
private:
    vector<Animal> animals;
    int months;
    int births;
    int deaths;
    int food;
    int medicine;

    const int capacity = 50;
    const int winningMonth = 36;
    const int maxFood = 60;
    const int maxMedicine = 30;

    void addPair(string group, string species)
    {
        animals.push_back(Animal(species, group, "female"));
        animals.push_back(Animal(species, group, "male"));
    }

    int countAnimals(string species, string gender) const
    {
        int count = 0;
        for (const Animal& animal : animals)
        {
            if (animal.getSpecies() == species &&
                (gender == "any" || animal.getGender() == gender))
                count++;
        }
        return count;
    }

    // The game ends if a species disappears OR
    // no longer has both a living male and female.
    bool speciesCanReproduce(bool showMessage) const
    {
        const string names[] = {
            "cat", "dog", "goldfish", "shark", "eagle", "parakeet"
        };

        for (string name : names)
        {
            int females = countAnimals(name, "female");
            int males = countAnimals(name, "male");

            if (females + males == 0)
            {
                if (showMessage)
                    cout << "\nGAME OVER! " << name << " is extinct.\n";
                return false;
            }
            if (females == 0 || males == 0)
            {
                if (showMessage)
                    cout << "\nGAME OVER! " << name
                         << " can no longer reproduce.\n";
                return false;
            }
        }
        return true;
    }

    bool validAnimal(string species, string group, string gender,
                     int age, int health, int savedMonths) const
    {
        bool validGroup =
            ((species == "cat" || species == "dog") && group == "mammal") ||
            ((species == "goldfish" || species == "shark") && group == "fish") ||
            ((species == "eagle" || species == "parakeet") && group == "bird");

        return validGroup && (gender == "female" || gender == "male") &&
               age >= 0 && age <= savedMonths && health > 0 && health <= 100;
    }

    // Show animal numbers in warnings so the player can act right away.
    void showWarnings() const
    {
        bool warned = false;
        for (int i = 0; i < (int)animals.size(); i++)
        {
            const Animal& a = animals[i];
            if (a.isSick() || a.getHunger() >= 80 || a.getHealth() <= 40)
            {
                cout << "WARNING: Animal #" << i + 1 << " ("
                     << a.getGender() << " " << a.getSpecies() << "): ";
                if (a.isSick()) cout << "SICK ";
                if (a.needsFood()) cout << "NEEDS FOOD ";
                if (a.getHealth() <= 40) cout << "LOW HEALTH ";
                cout << "[Health: " << a.getHealth() << "/100 ("
                     << a.getHealth() << "%), Hunger: " << a.getHunger()
                     << "/100 (" << a.getHunger() << "%)]";
                if (countAnimals(a.getSpecies(), a.getGender()) == 1)
                    cout << " -- LAST " << a.getGender() << " of this species!";
                cout << "\n";
                warned = true;
            }
        }
        if (warned)
            cout << "Use option 6 for food or 7 for medicine before advancing.\n";
    }

    // Separate lists show exactly who needs food and medicine.
    void careReport() const
    {
        cout << "\n========== ANIMAL CARE REPORT ==========\n";
        cout << "Health: 100% is best | Hunger: 0% is best\n";
        cout << "NEEDS MEDICINE (sick animals):\n";
        int sickCount = 0;
        for (int i = 0; i < (int)animals.size(); i++)
        {
            const Animal& a = animals[i];
            if (a.isSick())
            {
                cout << "  #" << i + 1 << " - " << a.getGender() << " "
                     << a.getSpecies() << " (Health: " << a.getHealth()
                     << "/100, " << a.getHealth() << "%)\n";
                sickCount++;
            }
        }
        if (sickCount == 0) cout << "  None.\n";

        cout << "NEEDS FOOD (hunger 50% or higher):\n";
        int hungryCount = 0;
        for (int i = 0; i < (int)animals.size(); i++)
        {
            const Animal& a = animals[i];
            if (a.needsFood())
            {
                cout << "  #" << i + 1 << " - " << a.getGender() << " "
                     << a.getSpecies() << " (Hunger: " << a.getHunger()
                     << "/100, " << a.getHunger() << "%)\n";
                hungryCount++;
            }
        }
        if (hungryCount == 0) cout << "  None.\n";
        cout << "Sick: " << sickCount << " | Hungry: " << hungryCount << "\n";
        cout << "========================================\n";
    }

    int countSick() const
    {
        int count = 0;
        for (const Animal& a : animals)
            if (a.isSick()) count++;
        return count;
    }

    int countHungry() const
    {
        int count = 0;
        for (const Animal& a : animals)
            if (a.needsFood()) count++;
        return count;
    }

    // Get a valid animal number for feeding or treatment.
    int chooseAnimal()
    {
        cout << "Enter the animal number (1-" << animals.size() << "): ";
        int number;
        if (!(cin >> number))
        {
            if (cin.eof()) return -1;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid animal number.\n";
            return -1;
        }
        if (number < 1 || number > (int)animals.size())
        {
            cout << "Animal number out of range.\n";
            return -1;
        }
        return number - 1;
    }

public:
    // The game begins with 12 healthy, 0-month-old animals.
    Ark()
    {
        months = 0;
        births = 0;
        deaths = 0;
        food = 20;
        medicine = 6;
        addPair("mammal", "cat");
        addPair("mammal", "dog");
        addPair("fish", "goldfish");
        addPair("fish", "shark");
        addPair("bird", "eagle");
        addPair("bird", "parakeet");
    }

    // Returns true when the player wins or loses.
    bool nextMonth()
    {
        months++;
        cout << "\n========== MONTH " << months << " ==========\n";

        // Restock food based on how many animals need to be cared for.
        food = min(maxFood, food + max(3, ((int)animals.size() + 4) / 5));
        medicine = min(maxMedicine, medicine + max(1, (int)animals.size() / 15));

        for (Animal& animal : animals)
        {
            animal.ageOneMonth();
            animal.growHungry();
        }

        int becameSick = 0;
        int died = 0;
        for (int i = 0; i < (int)animals.size(); )
        {
            // Existing sickness causes damage; a healthy animal has a
            // 5% chance to become sick. Nobody dies without warning.
            if (animals[i].isSick())
                animals[i].sufferIllness();
            else if (rand() % 100 < 5)
            {
                animals[i].becomeSick();
                becameSick++;
                cout << "A " << animals[i].getGender() << " "
                     << animals[i].getSpecies() << " became sick.\n";
            }

            if (animals[i].getHealth() == 0)
            {
                cout << "A " << animals[i].getGender() << " "
                     << animals[i].getSpecies() << " died from poor health.\n";
                animals.erase(animals.begin() + i);
                deaths++;
                died++;
            }
            else
                i++;
        }

        // Check immediately after deaths, before births.
        if (!speciesCanReproduce(true))
            return true;

        int oldPopulation = (int)animals.size();
        int born = 0;
        int skipped = 0;

        for (int i = 0; i < oldPopulation; i++)
        {
            // Copy the mother before push_back can resize the vector.
            Animal mother = animals[i];
            if (mother.readyToGiveBirth())
            {
                if ((int)animals.size() < capacity)
                {
                    string sex = (rand() % 2 == 0) ? "female" : "male";
                    animals.push_back(Animal(mother.getSpecies(),
                                             mother.getGroup(), sex));
                    births++;
                    born++;
                }
                else
                    skipped++;
            }
        }

        cout << "New illnesses: " << becameSick << " | Births: " << born
             << " | Deaths: " << died << "\n";
        if (skipped > 0)
            cout << skipped << " birth(s) skipped; the ark is full.\n";
        cout << "Population: " << animals.size() << "/" << capacity << "\n";
        cout << "Food: " << food << " | Medicine: " << medicine << "\n";
        cout << "Care alert: " << countSick() << " sick, " << countHungry()
             << " hungry animal(s).\n";
        showWarnings();

        if (months >= winningMonth)
        {
            cout << "\nYOU WIN! All six species survived to month 36\n"
                 << "and every species can still reproduce!\n";
            return true;
        }
        return false;
    }

    void checkInventory() const
    {
        cout << "\n========== ANIMAL INVENTORY ==========\n";
        cout << "Health: 100% is best | Hunger: 0% is best\n";
        cout << "NEEDS FOOD at 50% hunger; health drops at 80% hunger.\n";
        for (int i = 0; i < (int)animals.size(); i++)
            animals[i].displayInfo(i + 1);
        cout << "\nTotal animals: " << animals.size() << "/" << capacity << "\n";
        cout << "Births: " << births << " | Deaths: " << deaths << "\n";
        cout << "Food: " << food << " | Medicine: " << medicine << "\n";
        cout << "Care alert: " << countSick() << " sick, " << countHungry()
             << " hungry animal(s). Check option 9 for details.\n";
        cout << "======================================\n";
    }

    void breedingReport() const
    {
        const string names[] = {
            "cat", "dog", "goldfish", "shark", "eagle", "parakeet"
        };
        cout << "\n========== BREEDING REPORT ==========\n";
        for (string name : names)
        {
            int females = countAnimals(name, "female");
            int males = countAnimals(name, "male");
            cout << name << ": " << females << " female(s), "
                 << males << " male(s)";
            if (females == 1 || males == 1)
                cout << " -- only one of at least one sex";
            cout << "\n";
        }
        showWarnings();
        cout << "=====================================\n";
    }

    void feedAnimal()
    {
        if (food == 0)
        {
            cout << "No food left! More arrives next month.\n";
            return;
        }
        careReport();
        int i = chooseAnimal();
        if (i < 0) return;
        if (!animals[i].needsFood() && animals[i].getHealth() == 100)
        {
            cout << "That animal is not hungry and has full health; no food used.\n";
            return;
        }
        animals[i].feed();
        food--;
        cout << "Fed animal #" << i + 1 << ". Hunger: "
             << animals[i].getHunger() << "/100 ("
             << animals[i].getHunger() << "%), Health: "
             << animals[i].getHealth() << "/100 ("
             << animals[i].getHealth() << "%). "
             << (animals[i].isSick() ? "Still SICK; give medicine to cure it.\n"
                                      : "Not sick.\n");
        cout << "Food remaining: " << food << "\n";
    }

    void treatAnimal()
    {
        if (medicine == 0)
        {
            cout << "No medicine left! More arrives next month.\n";
            return;
        }
        careReport();
        int i = chooseAnimal();
        if (i < 0) return;
        if (!animals[i].isSick())
        {
            cout << "That animal is not sick; save medicine for a sick animal.\n";
            return;
        }
        animals[i].treat();
        medicine--;
        cout << "Treated animal #" << i + 1 << ". Sickness cured, Health: "
             << animals[i].getHealth() << "/100 ("
             << animals[i].getHealth() << "%)."
             << (animals[i].needsFood() ? " It still NEEDS FOOD.\n" : "\n");
        cout << "Medicine remaining: " << medicine << "\n";
    }

    // Saves ALL progress locally. No cloud or database is needed.
    bool saveGame() const
    {
        ofstream file("ark_save.txt");
        if (!file) return false;

        file << "NOAH_SAVE_V4\n";
        file << months << " " << births << " " << deaths << " "
             << food << " " << medicine << " " << animals.size() << "\n";
        for (const Animal& animal : animals)
        {
            file << animal.getSpecies() << " " << animal.getGroup() << " "
                 << animal.getGender() << " " << animal.getAge() << " "
                 << animal.getHealth() << " " << animal.isSick() << " "
                 << animal.getHunger() << "\n";
        }
        return (bool)file;
    }

    // Compatible with older V2 and V3 save files (hunger starts at 0).
    bool loadGame()
    {
        ifstream file("ark_save.txt");
        if (!file) return false;
        string version;
        if (!(file >> version)) return false;
        if (version != "NOAH_SAVE_V4" && version != "NOAH_SAVE_V3" &&
            version != "NOAH_SAVE_V2")
            return false;

        int savedMonths, savedBirths, savedDeaths, savedFood = 12;
        int savedMedicine = 6, count;
        if (!(file >> savedMonths >> savedBirths >> savedDeaths))
            return false;

        if (version == "NOAH_SAVE_V4" || version == "NOAH_SAVE_V3")
        {
            if (!(file >> savedFood >> savedMedicine >> count)) return false;
        }
        else
        {
            if (!(file >> count)) return false;
        }

        if (savedMonths < 0 || savedMonths >= winningMonth ||
            savedBirths < 0 || savedDeaths < 0 ||
            savedFood < 0 || savedFood > maxFood ||
            savedMedicine < 0 || savedMedicine > maxMedicine ||
            count < 0 || count > capacity ||
            12LL + savedBirths - savedDeaths != count)
            return false;

        vector<Animal> loadedAnimals;
        for (int i = 0; i < count; i++)
        {
            string species, group, gender;
            int age, health = 100, sick = 0, hunger = 0;
            if (!(file >> species >> group >> gender >> age))
                return false;
            if (version == "NOAH_SAVE_V4" || version == "NOAH_SAVE_V3")
            {
                if (!(file >> health >> sick)) return false;
                if (sick != 0 && sick != 1) return false;
            }
            if (version == "NOAH_SAVE_V4")
            {
                if (!(file >> hunger)) return false;
                if (hunger < 0 || hunger > 100) return false;
            }
            if (!validAnimal(species, group, gender, age, health, savedMonths))
                return false;
            loadedAnimals.push_back(Animal(species, group, gender,
                                           age, health, sick == 1, hunger));
        }

        // Never replace the current game with an invalid save file.
        Ark loaded;
        loaded.animals = loadedAnimals;
        if (!loaded.speciesCanReproduce(false)) return false;

        animals = loadedAnimals;
        months = savedMonths;
        births = savedBirths;
        deaths = savedDeaths;
        food = savedFood;
        medicine = savedMedicine;
        return true;
    }

    void play()
    {
        cout << "=======================================\n";
        cout << "       NOAH'S ARK INVENTORY GAME\n";
        cout << "=======================================\n";
        cout << "Reach month 36 with all six species able to reproduce!\n";
        cout << "Watch hunger and sickness; feed hungry animals and treat sick ones.\n";
        cout << "Health: 100% is healthy. Hunger: 0% is full, 100% is starving.\n";

        // Ask whether to resume when a save exists.
        ifstream savedFile("ark_save.txt");
        if (savedFile)
        {
            cout << "\nSaved game found! Continue? (y/n): ";
            char answer;
            while (true)
            {
                if (!(cin >> answer)) return;
                if (answer == 'y' || answer == 'Y')
                {
                    if (loadGame())
                        cout << "Saved game loaded. Welcome back!\n";
                    else
                        cout << "Invalid save file. Starting a new game.\n";
                    break;
                }
                if (answer == 'n' || answer == 'N')
                {
                    cout << "Starting a new game.\n";
                    break;
                }
                cout << "Please enter y or n: ";
            }
        }

        cout << "\nCurrent population: " << animals.size() << "\n";
        while (true)
        {
            cout << "\nMonth " << months << "/36 | Animals "
                 << animals.size() << "/50 | Food " << food
                 << " | Medicine " << medicine
                 << " | Sick " << countSick() << " | Hungry " << countHungry()
                 << "\n";
            cout << "1 - Let another month pass\n";
            cout << "2 - Check inventory and health\n";
            cout << "3 - Quit (automatically save)\n";
            cout << "4 - Save game\n";
            cout << "5 - Load saved game\n";
            cout << "6 - Feed an animal\n";
            cout << "7 - Give an animal medicine\n";
            cout << "8 - Check breeding status and warnings\n";
            cout << "9 - See who needs food or medicine\n";
            cout << "Enter your choice (1-9): ";

            int choice;
            if (!(cin >> choice))
            {
                if (cin.eof())
                {
                    cout << (saveGame() ? "\nProgress automatically saved.\n"
                                        : "\nCould not save progress.\n");
                    break;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter a number from 1 to 9.\n";
                continue;
            }

            if (choice == 1)
            {
                if (nextMonth())
                {
                    // Do not resume a completed (won or lost) game.
                    remove("ark_save.txt");
                    break;
                }
            }
            else if (choice == 2) checkInventory();
            else if (choice == 3)
            {
                cout << (saveGame() ? "Progress saved to ark_save.txt.\n"
                                    : "Could not save your progress.\n");
                cout << "Thanks for playing!\n";
                break;
            }
            else if (choice == 4)
                cout << (saveGame() ? "Game saved to ark_save.txt.\n"
                                    : "Save failed.\n");
            else if (choice == 5)
                cout << (loadGame() ? "Saved game loaded.\n"
                                    : "No valid save found.\n");
            else if (choice == 6) feedAnimal();
            else if (choice == 7) treatAnimal();
            else if (choice == 8) breedingReport();
            else if (choice == 9) careReport();
            else cout << "Invalid choice. Enter 1-9.\n";
        }
    }
};

int main()
{
    srand((unsigned int)time(NULL));

    Ark ark;
    ark.play();
    return 0;
}
