#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>

struct AttackType
{
    int Damage;
};

struct ItemType
{
    int Heal;
};

class PlayerInfo
{
    public: // Public info.

    std::string Name; // Name of player.
    int Level; // Level of player.
    std::unordered_map<std::string, ItemType> Inventory; // The items in the player's inventory.
    std::unordered_map<std::string, AttackType> Attacks; // Attacks the player will be able to use.

    private: // Private info.

};

class BattleInfo 
{
    public:
    std::string EnemyChosen;
    std::vector<int> EnemiesOnBattle;

    private:
    int BattleTime;

};

PlayerInfo Player;

std::unordered_map<std::string, std::vector<std::string>> ChoiceStates =
{
    {"Menu", {"Start", "Exit"}},
    {"Battle", {"Attack", "Interact", "Items", "Flee"}},
    {"Direction", {"North", "South", "East", "West"}}
};

std::unordered_map<std::string, std::string> OtherStates =
{
    {"FleeSuccess", "You fled from the battle."},
    {"FleeFail", "You tried to flee but it failed."},
    {"FleeBossFail", "You cannot flee from a boss battle."}
};

void Attack()
{
    std::cout << "You attacked.\n";
}

void Interact()
{
    std::cout << "You interacted.\n";
}

void Items()
{
    std::cout << "Opened inventory.\n";
    std::cout << "Items:\n";

    for (const auto& [Name, ItemData] : Player.Inventory)
    {
        std::cout << "- " << Name << " (heals " << ItemData.Heal << " HP)\n";
    }
}

void Flee()
{
    std::cout << "Tried to flee.\n";
}

std::unordered_map<
    std::string,
    std::unordered_map<std::string, std::function<void()>>
> StateTable =
{
    {
        "Battle",
        {
            {"Attack", Attack},
            {"Interact", Interact},
            {"Items", Items},
            {"Flee", Flee}
        }
    }
};

void ChangeChoiceState(const std::string& StateChosen)
{
    auto ChoiceIt = ChoiceStates.find(StateChosen);
    if (ChoiceIt != ChoiceStates.end())
    {
        std::cout << "[" << StateChosen << "]\n";
        for (const auto& Option : ChoiceIt->second)
        {
            std::cout << "- " << Option << '\n';
        }
        return;
    }

    auto OtherIt = OtherStates.find(StateChosen);
    if (OtherIt != OtherStates.end())
    {
        std::cout << OtherIt->second << '\n';
        return;
    }

    std::cout << "Invalid state.\n";
}

void RunChoice(const std::string& State, const std::string& Choice)
{
    auto StateIt = StateTable.find(State);
    if (StateIt == StateTable.end())
    {
        std::cout << "Invalid state.\n";
        return;
    }

    auto ChoiceIt = StateIt->second.find(Choice);
    if (ChoiceIt == StateIt->second.end())
    {
        std::cout << "Invalid choice.\n";
        return;
    }

    ChoiceIt->second();
}

int main()
{
    Player.Name = "Player";
    Player.Inventory = {
        {"Bread", {10}},
        {"Potion", {25}}
    };
    Player.Attacks = {
        {"Punch", {5}}
    };

    ChangeChoiceState("Menu");

    std::cout << "\n--- Battle Example ---\n";
    ChangeChoiceState("Battle");

    std::cout << "\n--- Player chose Items ---\n";
    RunChoice("Battle", "Items");

    return 0;
}