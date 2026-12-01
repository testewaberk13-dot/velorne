# Répartition des tables de jeu3d.html (gelé, commit 08c7b12) dans les fichiers d'export G-02.
# Toute table globale du jeu non listée ici doit figurer dans NON_EXPORTEES avec sa raison (contrôlé par export.py).
SOURCE_COMMIT = "08c7b12"

FICHIERS = {
  "competences": ["GRIMOIRE", "MAGIC_DATA", "MAGIC_TIERS", "MAGIC_PITY_AT", "MAGIC_PITY_MIN_TIER", "DOUBLE_MAGIC_RATE",
                  "MAGIC_KEYS", "MAGIC_CATS", "ELEMENTS", "SYNERGIES", "SECRET_SPELLS", "TRANSFORMS", "FUSIONS", "SPINS",
                  "NM_CATS", "NM_MP", "NMD", "GRIM_PRICE", "ARCHMAGE", "RESO"],
  "ennemis": ["ENEMIES", "BOSS_LINKS", "RBOSS", "RBOSS3", "RBOSS4", "RBOSS5", "LOOT", "LOOT_RARITY", "AMBUSH",
              "DUNGEON_ROOMS", "WORLD.spawns"],
  "quetes": ["MISSIONS", "SIDEQ", "ARCS", "PLACES", "SAGA", "SAGA_LOOT", "SAGA_TIER", "CONTRACTS", "SCRIPTED", "DRAGON_Q",
             "CHAL_POOL", "CTX_LINES", "LORE", "LORE_BASE", "TIPS", "CYCLES", "PLACE", "SEAL_KEYS"],
  "objets": ["REG", "WEAPON_LIST", "ARMOR_LIST", "ARMOR_CATS", "ACCESSORY_LIST", "MATERIAL_LIST", "MISC_LIST", "INV_CATS",
             "RECIPES", "SHOP", "SHOP_RECIPES", "STATIONS", "SETS", "SET", "ENCHANTS", "MEALS", "FISH", "RARITY",
             "STARTER_GEAR", "START_WEAPON", "EQUIP_SLOTS", "EQUIP_SLOT_NAME", "ROW2_LOOT", "ROW3_LOOT", "ROW4_LOOT",
             "ROW5_LOOT", "SOUTH_LOOT", "MARKET_CFG", "WORLD.chests"],
  "pnj": ["WORLD.npcs", "NARR_NPCS", "NEW_NPC", "NNPC", "MASTERS", "COMPANIONS", "MOUNTS", "FACTIONS", "REP_AT", "REP_BONUS",
          "REP_LINE", "REP_NPC", "REP_RANKS", "REP_REWARD", "REL_AT", "REL_LV", "SOUTH_TALK", "TRAVELER_LINES",
          "TRAVELER_LOOKS", "TRAVELER_NAMES", "TITLES", "TITLE_RAR"],
  "zones": ["WORLD.zones", "REGION_NAMES", "REGION_ECO", "REGION_TILES", "REGION_WALLS", "SAFE_ZONES", "R25_ZONE", "TRAVEL",
            "VILLAGE_BOUNDS", "BIOME_TILES", "PROPS", "SOUTH_TIER", "SOUTH_WALLS", "ROW2_WALLS", "ROW3_WALLS", "ROW4_WALLS",
            "ROW5_WALLS", "ISLES_A", "ISLES_B", "GATE", "RITUAL_SITE", "WORLD.gateProp", "WORLD.dragonNest"],
  "personnage": ["RACES", "RACE_ORDER", "RACE_STAT_PROFILE", "STYLES", "TECHS", "PASSIVES", "SKILLS", "SKILL_LVL",
                 "MASTERY_UNLOCKS", "MASTERY_XP", "STAT_INFO", "STAT_KEYS", "RES_KEYS", "PROF", "PROF_PERK", "FINISHERS",
                 "RANKS", "CAMP_UP", "HOME_UP", "FACES", "HAIRS", "HAIR_LIST", "HAIR_LABEL", "HAIR_COLORS",
                 "HAIR_COLOR_LIST", "HAIR_HEX", "HAIR_NAMES", "BEARD_LIST", "BEARD_LABEL", "EYES", "EYE_LIST", "EYE_LABEL",
                 "SKINS", "SKIN_HEX", "SKIN_NAMES", "HUMAN_SKINS", "HORN_COLORS", "CLOTH_LIST", "TORSO_LIST", "LEGS_LIST",
                 "FEET_LIST"],
  "audio": ["SND", "SFX", "MUSIC", "TRACKS"],
  # Grille du monde : MW × MH = 288 × 504 cases (calques de tuiles, collisions, régions) et 7 839 décors placés.
  "monde": ["MW", "MH", "W0", "H0", "WORLD.cells", "WORLD.solid", "WORLD.region", "WORLD.props"],
}

# Tables globales volontairement non exportées : état d'exécution, rendu 2D, interface, entrées.
NON_EXPORTEES = {
  "rendu": ["B2D", "B2D_AIMST", "B2D_DIRA", "B2D_FACE", "B2D_MC", "B2D_MSEC", "B2D_NOOP", "B2D_SEC", "B2D_TC", "AMC", "ASC",
            "CRC", "ILC", "LUC", "MDC", "NCC", "RNC", "SNC", "SPC", "TMC", "CHST", "CLOUD", "DIRV", "FIRE_PAL", "FLASH",
            "FLC", "FOG", "GFXQ", "GLOW", "GRASS_PAL", "GRIM_ICONS", "IMG", "LIGHT", "MINIMAP", "MOUNT_PAL", "PALS",
            "R25", "R25B", "R25T", "RECOLOR_CACHE", "SPELL_ICONS", "TUFT", "ANIM_T", "TITLE_SHOTS", "DYN",
            "CHARS", "ENV"],  # CHARS, ENV : découpage des planches de sprites 2D (assets/data.js)
  "interface et entrées": ["ACTION_LABEL", "AIM_CONE", "CONFIG", "DEFAULT_KEYS", "INVUI", "J_TABS", "LOG_ICON", "MENU_TABS",
                           "PAD", "PAD_LABEL", "PAD_MAP", "PS_LABEL", "SUI", "TITLE", "TOUCH", "TOUCH_BTNS", "CR_STEPS",
                           "CREDITS"],
  "état d'exécution": ["REACH", "TM_HIST", "FISHING", "MARKET_BACKEND", "WORLD.V", "WORLD.grid", "WORLD._pc"],
  "doublon (même objet qu'une table exportée)": ["MAGIC_FAMILIES"],  # rempli à l'identique depuis MAGIC_DATA
  "fonction (pas une table)": ["CRAFT_XP", "RB_ITEM"],
}
