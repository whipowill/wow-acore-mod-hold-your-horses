/*
 * Hold Your Horses: a mount can only be used with the riding skill it takes.
 * Released under the GNU AGPL v3 license (see LICENSE).
 */

#include "ModHoldYourHorses.h"
#include "Chat.h"
#include "Config.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"

#include <algorithm>
#include <unordered_map>

// The game asks for the riding skill only when a mount is learned. Whoever gets the spell another way (mounts shared per account, a GM) can ride at level 1.
// Only mounts the character knows are looked at: the rides of quests, events and vehicles are cast by something else, and stay as they are.

static bool HoldYourHorses_Enable = true;
static std::unordered_map<uint32, uint32> s_itemRank;          // mount spell -> the lowest riding skill an item that teaches it asks for

static uint32 RankFor(SpellInfo const* mount)
{
    int32 ground = 0, flight = 0;
    for (SpellEffectInfo const& effect : mount->Effects)
    {
        if (effect.ApplyAuraName == SPELL_AURA_MOD_INCREASE_MOUNTED_SPEED)
            ground = std::max(ground, effect.CalcValue());
        else if (effect.ApplyAuraName == SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED)
            flight = std::max(flight, effect.CalcValue());
    }
    if (flight)
        return flight > 150 ? 300 : 225;
    if (ground)
        return ground > 60 ? 150 : 75;

    // no speed of its own: it goes as fast as its rider can ride
    auto const itr = s_itemRank.find(mount->Id);
    return itr != s_itemRank.end() ? itr->second : 75;
}

class HoldYourHorsesWorld : public WorldScript
{
public:
    HoldYourHorsesWorld() : WorldScript("HoldYourHorsesWorld", { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP }) {}

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        HoldYourHorses_Enable = sConfigMgr->GetOption<bool>("HoldYourHorses.Enable", true);
    }

    void OnStartup() override
    {
        for (auto const& [entry, item] : *sObjectMgr->GetItemTemplateStore())
        {
            if (item.RequiredSkill != SKILL_RIDING || !item.RequiredSkillRank)
                continue;
            for (_Spell const& spell : item.Spells)
                if (spell.SpellId > 0 && spell.SpellTrigger == ITEM_SPELLTRIGGER_LEARN_SPELL_ID)
                {
                    uint32& rank = s_itemRank[spell.SpellId];
                    rank = rank ? std::min(rank, item.RequiredSkillRank) : item.RequiredSkillRank;
                }
        }
    }
};

class HoldYourHorsesSpell : public AllSpellScript
{
public:
    HoldYourHorsesSpell() : AllSpellScript("HoldYourHorsesSpell", { ALLSPELLHOOK_ON_SPELL_CHECK_CAST }) {}

    void OnSpellCheckCast(Spell* spell, bool /*strict*/, SpellCastResult& res) override
    {
        if (!HoldYourHorses_Enable || res != SPELL_CAST_OK || spell->IsTriggered())
            return;

        SpellInfo const* mount = spell->GetSpellInfo();
        if (!mount->HasAura(SPELL_AURA_MOUNTED) || !spell->GetCaster())
            return;

        Player* player = spell->GetCaster()->ToPlayer();
        if (!player || player->IsGameMaster() || !player->HasSpell(mount->Id))
            return;

        uint32 const rank = RankFor(mount);
        if (player->GetBaseSkillValue(SKILL_RIDING) >= rank)
            return;

        ChatHandler(player->GetSession()).SendNotification("You need {} riding skill for this mount.", rank);
        res = SPELL_FAILED_DONT_REPORT;
    }
};

void AddHoldYourHorsesScripts()
{
    new HoldYourHorsesWorld();
    new HoldYourHorsesSpell();
}
