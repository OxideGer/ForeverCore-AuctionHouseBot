/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "AuctionHouseBotPlatform.h"
#include "AuctionHouseMgr.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "RBAC.h"
#include "ScriptMgr.h"

using namespace Trinity::ChatCommands;

class auction_house_bot_world : public WorldScript
{
public:
    auction_house_bot_world() : WorldScript("auction_house_bot_world") { }

    void OnConfigLoad(bool reload) override
    {
        if (reload)
            AuctionBotPlatform::LoadConfig();
    }

    void OnWorldInitialized() override { AuctionBotPlatform::Load(); }
};

class auction_house_bot_auctions : public AuctionHouseScript
{
public:
    auction_house_bot_auctions() : AuctionHouseScript("auction_house_bot_auctions") { }

    void OnAuctionAdd(AuctionHouseObject* /*ah*/, AuctionPosting* auction) override { AuctionBotPlatform::NoteOwner(auction->Owner); }

    bool CanAuctionBotBuy(AuctionPosting const* auction) override
    {
        return AuctionBotPlatform::BuyFromBots() || !AuctionBotPlatform::IsPlatformBot(auction->Owner);
    }

    bool IsAuctionBotStock(AuctionPosting const* auction) override
    {
        return AuctionBotPlatform::CountBotListings() && AuctionBotPlatform::IsPlatformBot(auction->Owner);
    }
};

class auction_house_bot_commands : public CommandScript
{
public:
    auction_house_bot_commands() : CommandScript("auction_house_bot_commands") { }

    // joins the core's .ahbot commands
    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable ahbotCommandTable =
        {
            { "platform", HandlePlatform, rbac::RBAC_PERM_COMMAND_AHBOT_STATUS, Console::Yes },
        };
        static ChatCommandTable commandTable =
        {
            { "ahbot", ahbotCommandTable },
        };
        return commandTable;
    }

    static bool HandlePlatform(ChatHandler* handler)
    {
        handler->SendSysMessage("AuctionHouseBot: " + AuctionBotPlatform::Describe());
        return true;
    }
};

void AddSC_auction_house_bot()
{
    new auction_house_bot_world();
    new auction_house_bot_auctions();
    new auction_house_bot_commands();
}
