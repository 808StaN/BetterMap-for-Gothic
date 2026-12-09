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

prototype MinimapOptionLabel(C_MENU_ITEM)
{
    C_MENU_ITEM_DEF();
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

instance MenuItem_Settings_Show(MinimapOptionLabel)
{
    text[0] = "Show minimap";
    posy = 1170;
};

instance MenuItem_Settings_ShowChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 1050;
    onchgsetoption = "ShowMinimap";
};

instance MenuItem_Settings_Position(MinimapOptionLabel)
{
    text[0] = "Minimap position";
    posy = 1660;
};

instance MenuItem_Settings_PositionChoice(MinimapOptionChoice)
{
    text[0] = "Top right|Top left";
    posy = 1540;
    onchgsetoption = "Position";
};

instance MenuItem_Settings_Inventory(MinimapOptionLabel)
{
    text[0] = "During inventory";
    posy = 2150;
};

instance MenuItem_Settings_InventoryChoice(MinimapOptionChoice)
{
    text[0] = "Move to left|Keep position|Hide";
    posy = 2030;
    onchgsetoption = "InventoryBehavior";
};

instance MenuItem_Settings_Dialogue(MinimapOptionLabel)
{
    text[0] = "During dialogue";
    posy = 2640;
};

instance MenuItem_Settings_DialogueChoice(MinimapOptionChoice)
{
    text[0] = "Hide|Show";
    posy = 2520;
    onchgsetoption = "DialogueBehavior";
};

instance MenuItem_Settings_Size(MinimapOptionLabel)
{
    text[0] = "Minimap size";
    posy = 3130;
};

instance MenuItem_Settings_SizeChoice(MinimapOptionChoice)
{
    text[0] = "50%|75%|100%|125%|150%|175%|200%";
    posy = 3010;
    onchgsetoption = "MinimapSize";
};

instance MenuItem_Settings_Orientation(MinimapOptionLabel)
{
    text[0] = "Map orientation";
    posy = 3620;
};

instance MenuItem_Settings_OrientationChoice(MinimapOptionChoice)
{
    text[0] = "Follow hero|North up";
    posy = 3500;
    onchgsetoption = "Orientation";
};

instance MenuItem_Settings_Compass(MinimapOptionLabel)
{
    text[0] = "Compass labels";
    posy = 4110;
};

instance MenuItem_Settings_CompassChoice(MinimapOptionChoice)
{
    text[0] = "North only|All directions|None";
    posy = 3990;
    onchgsetoption = "CompassLabels";
};

instance MenuItem_Settings_ZoomOut(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom out key";
    posy = 4600;
};

instance MenuItem_Settings_ZoomOutValue(MinimapKeyValue)
{
    text[0] = "Page Up";
    posy = 4480;
};

instance MenuItem_Settings_ZoomIn(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom in key";
    posy = 5090;
};

instance MenuItem_Settings_ZoomInValue(MinimapKeyValue)
{
    text[0] = "Page Down";
    posy = 4970;
};

instance MenuItem_Settings_Animations(MinimapOptionLabel)
{
    text[0] = "Map animations";
    posy = 5580;
};

instance MenuItem_Settings_AnimationsChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 5460;
    onchgsetoption = "MapAnimations";
};

instance MenuItem_Settings_WorldMap(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "World map key";
    posy = 6070;
};

instance MenuItem_Settings_WorldMapValue(MinimapKeyValue)
{
    text[0] = "F7";
    posy = 5950;
};

instance MenuItem_Settings_InteriorDimmingMode(MinimapOptionLabel)
{
    text[0] = "Darken surroundings indoors";
    posy = 6560;
};

instance MenuItem_Settings_InteriorDimmingModeChoice(MinimapOptionChoice)
{
    text[0] = "World map|Minimap|Both|Off";
    posy = 6440;
    onchgsetoption = "InteriorDimmingMode";
};

instance MenuItem_Settings_InteriorDimming(MinimapOptionLabel)
{
    text[0] = "Darkening strength";
    posy = 7050;
};

instance MenuItem_Settings_InteriorDimmingSlider(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_SLIDER;
    backpic = MENU_SLIDER_BACK_PIC;
    posx = 5400;
    posy = 6930;
    dimx = 2400;
    dimy = 350;
    flags = flags & ~IT_SELECTABLE;
    onchgsetoptionsection = "BetterMap";
    onchgsetoption = "InteriorDimming";
    userFloat[0] = 20;
    userString[0] = MENU_SLIDER_POS_PIC;
};

instance MenuItem_Settings_ExplorationMode(MinimapOptionLabel)
{
    text[0] = "Exploration Mode";
    posy = 7540;
};

instance MenuItem_Settings_ExplorationModeChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 7420;
    onchgsetoption = "ExplorationMode";
};

instance MenuItem_Settings_ExplorationRadius(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Exploration Radius: 25 m";
    posy = 8030;
};

instance MenuItem_Settings_ExplorationRadiusSlider(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_SLIDER;
    backpic = MENU_SLIDER_BACK_PIC;
    posx = 5400;
    posy = 7910;
    dimx = 2400;
    dimy = 350;
    flags = flags & ~IT_SELECTABLE;
    userFloat[0] = 18;
    userString[0] = MENU_SLIDER_POS_PIC;
};
