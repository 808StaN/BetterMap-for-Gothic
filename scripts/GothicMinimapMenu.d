META
{
    Parser = Menu;
    After = zUnionMenu.d;
    Namespace = GothicMinimap;
};

instance MenuItem_Union_Auto_GothicMinimap(C_MENU_ITEM_UNION_DEF)
{
    text[0] = "Gothic Minimap";
    onselaction[0] = SEL_ACTION_STARTMENU;
    onselaction_s[0] = "GothicMinimap:Menu_Settings";
};

instance Menu_Settings(C_MENU)
{
    C_MENU_DEF();
    backpic = MENU_BACK_PIC;
    items[0] = "";
    items[100] = "Union_menuitem_back";
    Menu_SearchItems("GOTHICMINIMAP:MENUITEM_SETTINGS_*");
};

instance MenuItem_Settings_Title(C_MENU_ITEM_DEF)
{
    type = MENU_ITEM_TEXT;
    text[0] = "Gothic Minimap";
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
    dimy = 750;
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
    onchgsetoptionsection = "GothicMinimap";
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
    posy = 1570;
};

instance MenuItem_Settings_ShowChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 1450;
    onchgsetoption = "ShowMinimap";
};

instance MenuItem_Settings_Position(MinimapOptionLabel)
{
    text[0] = "Minimap position";
    posy = 2120;
};

instance MenuItem_Settings_PositionChoice(MinimapOptionChoice)
{
    text[0] = "Top right|Top left";
    posy = 2000;
    onchgsetoption = "Position";
};

instance MenuItem_Settings_Inventory(MinimapOptionLabel)
{
    text[0] = "During inventory";
    posy = 2670;
};

instance MenuItem_Settings_InventoryChoice(MinimapOptionChoice)
{
    text[0] = "Move to left|Keep position|Hide";
    posy = 2550;
    onchgsetoption = "InventoryBehavior";
};

instance MenuItem_Settings_Dialogue(MinimapOptionLabel)
{
    text[0] = "During dialogue";
    posy = 3220;
};

instance MenuItem_Settings_DialogueChoice(MinimapOptionChoice)
{
    text[0] = "Hide|Show";
    posy = 3100;
    onchgsetoption = "DialogueBehavior";
};

instance MenuItem_Settings_Size(MinimapOptionLabel)
{
    text[0] = "Minimap size";
    posy = 3770;
};

instance MenuItem_Settings_SizeChoice(MinimapOptionChoice)
{
    text[0] = "50%|75%|100%|125%|150%|175%|200%";
    posy = 3650;
    onchgsetoption = "MinimapSize";
};

instance MenuItem_Settings_Orientation(MinimapOptionLabel)
{
    text[0] = "Map orientation";
    posy = 4320;
};

instance MenuItem_Settings_OrientationChoice(MinimapOptionChoice)
{
    text[0] = "Follow hero|North up";
    posy = 4200;
    onchgsetoption = "Orientation";
};

instance MenuItem_Settings_Compass(MinimapOptionLabel)
{
    text[0] = "Compass labels";
    posy = 4870;
};

instance MenuItem_Settings_CompassChoice(MinimapOptionChoice)
{
    text[0] = "North only|All directions|None";
    posy = 4750;
    onchgsetoption = "CompassLabels";
};

instance MenuItem_Settings_ZoomOut(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom out key";
    posy = 5420;
};

instance MenuItem_Settings_ZoomOutValue(MinimapKeyValue)
{
    text[0] = "Page Up";
    posy = 5300;
};

instance MenuItem_Settings_ZoomIn(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "Zoom in key";
    posy = 5970;
};

instance MenuItem_Settings_ZoomInValue(MinimapKeyValue)
{
    text[0] = "Page Down";
    posy = 5850;
};

instance MenuItem_Settings_Animations(MinimapOptionLabel)
{
    text[0] = "Map animations";
    posy = 6520;
};

instance MenuItem_Settings_AnimationsChoice(MinimapOptionChoice)
{
    text[0] = "Off|On";
    posy = 6400;
    onchgsetoption = "MapAnimations";
};

instance MenuItem_Settings_WorldMap(MinimapOptionLabel)
{
    flags = flags & ~IT_EFFECTS_NEXT;
    text[0] = "World map key";
    posy = 7070;
};

instance MenuItem_Settings_WorldMapValue(MinimapKeyValue)
{
    text[0] = "F7";
    posy = 6950;
};
