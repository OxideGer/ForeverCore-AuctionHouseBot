<div align="center">

<img src="images/forevercore-banner.png" alt="ForeverCore - Undermine Exchange" width="860">

# Undermine Exchange

**Teaches ForeverCore's Auction House Bot to tell bots from real players.**

![Status](https://img.shields.io/badge/status-beta-E9B95C)
![For](https://img.shields.io/badge/for-ForeverCore-0078D6)
![License](https://img.shields.io/badge/license-GPL--2.0-8E6CC8)

</div>

ForeverCore already has an Auction House Bot with a seller and a buyer. This small module adds what servers with playerbots miss.

An optional module for [ForeverCore](https://github.com/Karrz1/ForeverCore), a server for WoW Forever.

## What it does

| | | |
|---|---|---|
| 💰 | **Budget for real players** | The buyer can skip what bots put up for sale |
| 📦 | **Honest stock** | The seller can count the auctions of bots as stock, so the houses do not overflow |
| 🤖 | **Knows the bots** | Finds PlayerbotV2 or TortoiseBots by itself |

## Commands

| Command | Who | Effect |
|---|---|---|
| `.ahbot platform` | game masters | shows the bot platform that was found |

## What it needs

- A ForeverCore source with the small core hooks of this module, until ForeverCore includes them: [auction-house-bot](https://github.com/OxideGer/ForeverCore/tree/hooks/auction-house-bot)
- The module makes one small table in the characters database

## Install

1. In your ForeverCore source folder, get the module:

   ```
   git clone https://github.com/OxideGer/ForeverCore-AuctionHouseBot.git src/modules/AuctionHouseBot
   ```

2. Configure with the module and build the worldserver:

   ```
   cmake -DBUILD_AUCTION_HOUSE_BOT=1 ...
   ```

3. In `worldserver.conf.d`, rename `auction_house_bot.conf.dist` to `auction_house_bot.conf` and set:

   ```ini
   AuctionHouseBot.Buyer.BotListings = 0
   ```

All other settings of the Auction House Bot stay in `worldserver.conf`.

## State

The rules are covered by unit tests. A test server starts with it and finds PlayerbotV2. Not tested yet: buying and stocking with real bot auctions, and TortoiseBots.

- A bot is known from its first new auction on, and stays known over restarts

## More details

- [AuctionHouseBot](docs/DETAILS.md)

The notes in the module folders come from the ForeverCore source. Where they differ about testing, this page is newer.

## Credits and license

Made by Tempritscher (OxideGer) with the help of Claude Code.

Licensed under the [GNU General Public License, version 2](LICENSE), like TrinityCore and ForeverCore.

<sub>An unofficial fan project. Not affiliated with or endorsed by Blizzard Entertainment. World of Warcraft is a trademark of Blizzard Entertainment, Inc.</sub>
