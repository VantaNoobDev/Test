#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>

struct Item
{
    int Heal;
};

std::unordered_map<std::string, Item> Inventory =
{
    {"Bread", {10}},
    {"Potion", {25}}
};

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

    for (const auto& [Name, ItemData] : Inventory)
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
    ChangeChoiceState("Menu");

    std::cout << "\n--- Battle Example ---\n";
    ChangeChoiceState("Battle");

    std::cout << "\n--- Player chose Items ---\n";
    RunChoice("Battle", "Items");

    return 0;
}