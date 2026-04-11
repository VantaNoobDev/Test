#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>

//  DATA  //

struct AttackType
{
    int Damage;
};

struct ItemType
{
    std::unordered_map<std::string, int> Stats;
};

class PlayerInfo
{
public:
    std::string Name;
    int Level;

    std::unordered_map<std::string, ItemType> Inventory;
    std::unordered_map<std::string, AttackType> Attacks;
};

PlayerInfo Player;

//  STATES  //

const std::unordered_map<std::string, std::vector<std::string>> ChoiceStates =
{
    {"Menu", {"Start", "Exit"}},
    {"Battle", {"Attack", "Interact", "Items", "Flee"}},
    {"Direction", {"North", "South", "East", "West"}}
};

const std::unordered_map<std::string, std::string> OtherStates =
{
    {"FleeSuccess", "You fled from the battle."},
    {"FleeFail", "You tried to flee but it failed."},
    {"FleeBossFail", "You cannot flee from a boss battle."}
};

//  HELPERS  //

std::string replaceAll(std::string Str, const std::string& From, const std::string& To)
{
    size_t Pos = 0;

    while ((Pos = Str.find(From, Pos)) != std::string::npos)
    {
        Str.replace(Pos, From.length(), To);
        Pos += To.length();
    }

    return Str;
}

//  ACTIONS  //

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
    std::unordered_map<std::string, std::string> ItemStates =
    {
        {"Heal", "This item will heal [Replace this] of your hp!"},
        {"Mana", "This item will increase your current mana by [Replace this]!"},
        {"DamageBoost", "This item gives a damage boost of [Replace this]%!"}
    };

    std::cout << "Opened inventory.\nItems:\n";

    for (const auto& [itemName, itemData] : Player.Inventory)
    {
        for (const auto& [statName, value] : itemData.Stats)
        {
            auto it = ItemStates.find(statName);
            if (it == ItemStates.end())
                continue;

            std::cout << replaceAll(
                it->second,
                "[Replace this]",
                std::to_string(value)
            ) << "\n";
        }
    }
}

void Flee()
{
    std::cout << "Tried to flee.\n";
}

//  STATE TABLE  //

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

//  UI SYSTEM  //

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

//  MAIN  //

int main()
{
    Player.Name = "Player";
    Player.Level = 1;

    Player.Inventory = {
        {"Potion", { {{"Heal", 25}} }},
        {"Ether",  { {{"Mana", 15}} }},
        {"Sword",  { {{"DamageBoost", 10}} }}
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