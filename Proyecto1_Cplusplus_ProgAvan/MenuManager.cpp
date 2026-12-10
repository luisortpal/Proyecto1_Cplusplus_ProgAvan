#include "MenuManager.h"

void MenuManager::ConfigMenu()
{
    int selected_num = -1;

    while (selected_num != 0) {

        cout << "\t\tCONFIG MENU" << endl;
        cout << "1. Map Size" << endl;
        cout << "2. Spawn values" << endl;
        cout << "3. Player attributes" << endl;
        cout << "4. Shown info" << endl;
        cout << "0. RETURN" << endl;
        cout << "Select the number of the values you wish to change: ";
        cin >> selected_num;
        cout << endl;

        switch (selected_num) {
        case 0:
            break;

        case 1:
            MapMenu();
            break;

        case 2:
            SpawnMenu();
            break;

        case 3:
            PlayerMenu();
            break;

        case 4:
            InfoMenu();
            break;

        default:
            cout << "ERROR: Not a valid option. Try again." << endl;
            break;
        }
        cout << endl;
    }
    return;
}

void MenuManager::MapMenu()
{
    int width;
    int height;

    cout << "\t\tCHANGE MAP SIZE" << endl;
    cout << "Insert new width (Currently: " << ConfigVars::map_width << "): ";
    cin >> width;

    while (width < 1) {
        cout << "ERROR: Width must be greater that 0. Try again: ";
        cin >> width;
    }

    cout << "Insert new height (Currently: " << ConfigVars::map_height << "): ";
    cin >> height;

    while (height < 1) {
        cout << "ERROR: Height must be greater that 0. Try again: ";
        cin >> height;
    }

    ConfigVars::map_width = width;
    ConfigVars::map_height = height;
    cout << endl;
}

void MenuManager::SpawnMenu()
{
    int num_players;
    int num_barbarians;
    int num_thiefs;
    int num_objects;

    cout << "\t\tCHANGE SPAWN VALUES" << endl;
    cout << "Insert the desired number of players (Currently: " << ConfigVars::num_players << "): ";
    cin >> num_players;

    while (num_players < 1) {
        cout << "ERROR: Players must be greater that 0. Try again: ";
        cin >> num_players;
    }

    cout << "How many do you want them to be barbarians (Currently: " << ConfigVars::num_barbarians << "): ";
    cin >> num_barbarians;

    while (num_barbarians < 1 || num_barbarians >= num_players) {
        cout << "ERROR: Barbarians must be greater that 0 but fewer than the number of players. Try again: ";
        cin >> num_barbarians;
    }

    cout << "How many do you want them to be thiefs (Currently: " << ConfigVars::num_thiefs << "): ";
    cin >> num_thiefs;

    while (num_thiefs < 1 || num_thiefs >= num_players) {
        cout << "ERROR: Thiefs must be greater that 0 but fewer than the number of players. Try again: ";
        cin >> num_thiefs;
    }

    cout << "Insert the desired number of objects (Currently: " << ConfigVars::num_objects << "): ";
    cin >> num_objects;

    while (num_objects < 1) {
        cout << "ERROR: Objects must be greater that 0. Try again: ";
        cin >> num_objects;
    }

    ConfigVars::num_players = num_players;
    ConfigVars::num_barbarians = num_barbarians;
    ConfigVars::num_thiefs = num_thiefs;
    ConfigVars::num_objects = num_objects;

    cout << endl;
}

void MenuManager::PlayerMenu()
{
    int max_equipment_size;
    int max_buff_size;

    cout << "\t\tCHANGE PLAYER ATTRIBUTES" << endl;
    cout << "Insert max inventory size for all players (Currently: " << ConfigVars::max_equipment_size << "): ";
    cin >> max_equipment_size;

    while (max_equipment_size < 1) {
        cout << "ERROR: Size must be greater that 0. Try again: ";
        cin >> max_equipment_size;
    }

    cout << "Insert max active buffs for all players (Currently: " << ConfigVars::max_buff_size << "): ";
    cin >> max_buff_size;

    while (max_buff_size < 1) {
        cout << "ERROR: Size must be greater that 0. Try again: ";
        cin >> max_buff_size;
    }

    ConfigVars::max_equipment_size = max_equipment_size;
    ConfigVars::max_buff_size = max_buff_size;
    cout << endl;
}

void MenuManager::InfoMenu()
{
    int shouldShowPaths;
    int showCombatLogs;

    cout << "Show path taken by players each turn ";
    if (ConfigVars::shouldShowPaths)
        cout << "(Currently: 1 - TRUE): ";
    else
        cout << "(Currently: 0 - FALSE): ";
    cin >> shouldShowPaths;

    while (shouldShowPaths != 1 && shouldShowPaths != 0) {
        cout << "ERROR: Value must be 1 (true) or 0 (false). Try again: ";
        cin >> shouldShowPaths;
    }

    cout << "Show combat logs ";
    if (ConfigVars::showCombatLogs)
        cout << "(Currently: 1 - TRUE): ";
    else
        cout << "(Currently: 0 - FALSE): ";
    cin >> showCombatLogs;

    while (showCombatLogs != 1 && showCombatLogs != 0) {
        cout << "ERROR: Value must be 1 (true) or 0 (false). Try again: ";
        cin >> showCombatLogs;
    }

    ConfigVars::shouldShowPaths = shouldShowPaths;
    ConfigVars::showCombatLogs = showCombatLogs;
    cout << endl;
}

bool MenuManager::StartMenu()
{
    int selected_num = -1;
    
    while (selected_num != 0) {

        cout << "\t\tBATTLE ROYALE" << endl;
        cout << "1. START" << endl;
        cout << "2. CONFIGURE" << endl;
        cout << "0. EXIT" << endl;
        cout << "Select the number: ";
        cin >> selected_num;
        cout << endl;

        switch (selected_num) {
        case 0:
            break;

        case 1:
            return true;
            break;

        case 2:
            ConfigMenu();
            break;
        
        default:
            cout << "ERROR: Not a valid option. Try again." << endl;
            break;
        }

        cout << endl;
    }

    return false;
}

bool MenuManager::EndMenu(Player* winner)
{
    int selected_num = -1;

    cout << "The winner is (Id: " << winner->getId() << ", Name: " << winner->getName() << ")"<<endl<<endl;

   /* while (selected_num != 0) {
        cout << "\t\tEND" << endl;
        cout << "1. ANOTHER GAME" << endl;
        cout << "0. RETURN TO MENU" << endl;
        cout << "Select the number: ";
        cin >> selected_num;

        switch (selected_num) {
        case 0:
            break;

        case 1:
            return true;
            break;
            
        default:
            cout << "ERROR: Not a valid option. Try again." << endl;
            break;
        }

        cout << endl;
    }*/

    return false;
}
