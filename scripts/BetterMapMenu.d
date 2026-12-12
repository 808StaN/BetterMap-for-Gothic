META
{
    Parser = Menu;
    After = zUnionMenu.d;
    Namespace = BetterMap;
};

instance MenuItem_Union_Auto_BetterMap(C_MENU_ITEM_UNION_DEF)
{
    text[0] = "Better Map";
    onselaction[0] = SEL_ACTION_STARTMENU;
    onselaction_s[0] = "BetterMap:Menu_Settings";
};

instance Menu_Settings(C_MENU)
{
    C_MENU_DEF();
    backpic = MENU_BACK_PIC;
    items[0] = "";
    items[100] = "Union_menuitem_back";
    Menu_SearchItems("BETTERMAP:MENUITEM_SETTINGS_*");
};

instance MenuItem_Settings_Title(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_TEXT;
    text[0] = "Better Map";
    posx = 0;
    posy = 450;
    dimx = 8100;
    flags = (flags & ~IT_SELECTABLE) | IT_TXT_CENTER;
};

prototype BetterMapSectionHeading(C_MENU_ITEM)
{
    C_MENU_ITEM_DEF();
    type = MENU_ITEM_TEXT;
    posx = 400;
    dimx = 7600;
    dimy = 350;
    flags = flags & ~IT_SELECTABLE;
};

prototype BetterMapOptionLabel(C_MENU_ITEM)
{
    C_MENU_ITEM_DEF();
    fontname = MENU_FONT_SMALL;
    posx = 400;
    dimx = 7600;
    dimy = 480;
    flags = flags | IT_EFFECTS_NEXT;
    onselaction[0] = SEL_ACTION_UNDEF;
};

prototype MinimapOptionChoice(C_MENU_ITEM)
{
    C_MENU_ITEM_DEF();
    type = MENU_ITEM_CHOICEBOX;
    backpic = MENU_CHOICE_BACK_PIC;
    fontname = MENU_FONT_SMALL;
    posx = 5400;
    dimx = 2400;
    dimy = 350;
    flags = (flags & ~IT_SELECTABLE) | IT_TXT_CENTER;
    onchgsetoptionsection = "BetterMap";
};

prototype MinimapKeyValue(C_MENU_ITEM)
{
    C_MENU_ITEM_DEF();
    type = MENU_ITEM_TEXT;
    backpic = MENU_CHOICE_BACK_PIC;
    fontname = MENU_FONT_SMALL;
    posx = 5400;
    dimx = 2400;
    dimy = 350;
    flags = (flags & ~IT_SELECTABLE) | IT_TXT_CENTER;
};

instance MenuItem_Settings_Language(BetterMapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Language";
    posy = 800;
};

instance MenuItem_Settings_LanguageValue(MinimapKeyValue)
{
    text[0] = "English";
    posy = 680;
};

instance MenuItem_Settings_ExplorationModeHeading(BetterMapSectionHeading)
{
    text[0] = "EXPLORATION";
    posy = 820;
};

instance MenuItem_Settings_ExplorationMode(BetterMapOptionLabel)
{
    text[0] = "Exploration Mode";
    posy = 1170;
};

instance MenuItem_Settings_ExplorationModeChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 1050;
    onchgsetoption = "ExplorationMode";
};

instance MenuItem_Settings_ExplorationRadius(BetterMapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Exploration Radius: 25 m";
    posy = 1590;
};

instance MenuItem_Settings_ExplorationRadiusSlider(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_SLIDER;
    backpic = MENU_SLIDER_BACK_PIC;
    posx = 5400;
    posy = 1470;
    dimx = 2400;
    dimy = 350;
    flags = flags & ~IT_SELECTABLE;
    userFloat[0] = 18;
    userString[0] = MENU_SLIDER_POS_PIC;
};

instance MenuItem_Settings_ShowHeading(BetterMapSectionHeading)
{
    text[0] = "MINIMAP";
    posy = 2010;
};

instance MenuItem_Settings_Show(BetterMapOptionLabel)
{
    text[0] = "Show minimap";
    posy = 2300;
};

instance MenuItem_Settings_ShowChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 2180;
    onchgsetoption = "ShowMinimap";
};

instance MenuItem_Settings_Position(BetterMapOptionLabel)
{
    text[0] = "Minimap position";
    posy = 2720;
};

instance MenuItem_Settings_PositionChoice(MinimapOptionChoice)
{
    text[0] = "Top right|Top left";
    posy = 2600;
    onchgsetoption = "Position";
};

instance MenuItem_Settings_Size(BetterMapOptionLabel)
{
    text[0] = "Minimap size";
    posy = 3140;
};

instance MenuItem_Settings_SizeChoice(MinimapOptionChoice)
{
    text[0] = "50%|75%|100%|125%|150%|175%|200%";
    posy = 3020;
    onchgsetoption = "MinimapSize";
};

instance MenuItem_Settings_Orientation(BetterMapOptionLabel)
{
    text[0] = "Minimap orientation";
    posy = 3560;
};

instance MenuItem_Settings_OrientationChoice(MinimapOptionChoice)
{
    text[0] = "Follow hero|North up";
    posy = 3440;
    onchgsetoption = "Orientation";
};

instance MenuItem_Settings_Compass(BetterMapOptionLabel)
{
    text[0] = "Compass labels";
    posy = 3980;
};

instance MenuItem_Settings_CompassChoice(MinimapOptionChoice)
{
    text[0] = "North only|All directions|None";
    posy = 3860;
    onchgsetoption = "CompassLabels";
};

instance MenuItem_Settings_Inventory(BetterMapOptionLabel)
{
    text[0] = "During inventory";
    posy = 4400;
};

instance MenuItem_Settings_InventoryChoice(MinimapOptionChoice)
{
    text[0] = "Move to left|Keep position|Hide";
    posy = 4280;
    onchgsetoption = "InventoryBehavior";
};

instance MenuItem_Settings_Dialogue(BetterMapOptionLabel)
{
    text[0] = "During dialogue";
    posy = 4820;
};

instance MenuItem_Settings_DialogueChoice(MinimapOptionChoice)
{
    text[0] = "Hide|Show";
    posy = 4700;
    onchgsetoption = "DialogueBehavior";
};

instance MenuItem_Settings_WorldMapHeading(BetterMapSectionHeading)
{
    text[0] = "CONTROLS";
    posy = 5240;
};

instance MenuItem_Settings_WorldMap(BetterMapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Open world map";
    posy = 5530;
};

instance MenuItem_Settings_WorldMapValue(MinimapKeyValue)
{
    text[0] = "F7";
    posy = 5410;
};

instance MenuItem_Settings_ZoomIn(BetterMapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom in key";
    posy = 5950;
};

instance MenuItem_Settings_ZoomInValue(MinimapKeyValue)
{
    text[0] = "Page Down";
    posy = 5830;
};

instance MenuItem_Settings_ZoomOut(BetterMapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom out key";
    posy = 6370;
};

instance MenuItem_Settings_ZoomOutValue(MinimapKeyValue)
{
    text[0] = "Page Up";
    posy = 6250;
};

instance MenuItem_Settings_AnimationsHeading(BetterMapSectionHeading)
{
    text[0] = "APPEARANCE";
    posy = 6790;
};

instance MenuItem_Settings_Animations(BetterMapOptionLabel)
{
    text[0] = "Map animations";
    posy = 7080;
};

instance MenuItem_Settings_AnimationsChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 6960;
    onchgsetoption = "MapAnimations";
};

instance MenuItem_Settings_InteriorDimmingMode(BetterMapOptionLabel)
{
    text[0] = "Darken surroundings indoors";
    posy = 7500;
};

instance MenuItem_Settings_InteriorDimmingModeChoice(MinimapOptionChoice)
{
    text[0] = "World map|Minimap|Both|Off";
    posy = 7380;
    onchgsetoption = "InteriorDimmingMode";
};

instance MenuItem_Settings_InteriorDimming(BetterMapOptionLabel)
{
    text[0] = "Darkening strength";
    posy = 7920;
};

instance MenuItem_Settings_InteriorDimmingSlider(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_SLIDER;
    backpic = MENU_SLIDER_BACK_PIC;
    posx = 5400;
    posy = 7800;
    dimx = 2400;
    dimy = 350;
    flags = flags & ~IT_SELECTABLE;
    onchgsetoptionsection = "BetterMap";
    onchgsetoption = "InteriorDimming";
    userFloat[0] = 20;
    userString[0] = MENU_SLIDER_POS_PIC;
};
