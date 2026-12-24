#pragma once
// The signs of CMenuImages: arrows, check mark, caption buttons and so on.
//
// Each sign is drawn below on a grid, in the order of CMenuImages::IMAGES_IDS.
// The two numbers are the column and the row of its upper left corner in the
// picture. These are OpenMFC's own drawings.

namespace openmfc::detail::menu_images {

constexpr int kPictureSize = 9;

struct Sign {
    int left, top;
    const char* rows[kPictureSize];
};

constexpr Sign kSigns[] = {
    // IdArrowDown
    {2, 3, {"#####",
            " ### ",
            "  #  "}},
    // IdArrowRight
    {3, 2, {"#  ",
            "## ",
            "###",
            "## ",
            "#  "}},
    // IdCheck
    {1, 2, {"      #",
            "     ##",
            "#   ## ",
            "## ##  ",
            " ###   ",
            "  #    "}},
    // IdMinimize
    {1, 6, {"######",
            "######"}},
    // IdRestore: a window in front of another one
    {1, 0, {"  ######",
            "  ######",
            "  #    #",
            "###### #",
            "###### #",
            "#    ###",
            "#    #  ",
            "#    #  ",
            "######  "}},
    // IdClose
    {0, 1, {"##    ##",
            " ##  ## ",
            "  ####  ",
            "   ##   ",
            "  ####  ",
            " ##  ## ",
            "##    ##"}},
    // IdMaximize
    {0, 0, {"#########",
            "#########",
            "#       #",
            "#       #",
            "#       #",
            "#       #",
            "#       #",
            "#       #",
            "#########"}},
    // IdArrowUp
    {2, 3, {"  #  ",
            " ### ",
            "#####"}},
    // IdArrowShowAll: two angles that point down
    {3, 1, {"#   #",
            "## ##",
            " ### ",
            "  #  ",
            "#   #",
            "## ##",
            " ### ",
            "  #  "}},
    // IdArrowLeft
    {4, 2, {"  #",
            " ##",
            "###",
            " ##",
            "  #"}},
    // IdCloseSmall
    {1, 2, {"##  ##",
            " #### ",
            "  ##  ",
            " #### ",
            "##  ##"}},
    // IdMoreButtons: two angles that point right
    {0, 2, {"##  ##  ",
            " ##  ## ",
            "  ##  ##",
            " ##  ## ",
            "##  ##  "}},
    // IdRadio
    {2, 2, {" ### ",
            "#####",
            "#####",
            "#####",
            " ### "}},
    // IdArrowDownLarge
    {0, 3, {"#########",
            " ####### ",
            "  #####  ",
            "   ###   ",
            "    #    "}},
    // IdArrowRightLarge
    {3, 1, {"#   ",
            "##  ",
            "### ",
            "####",
            "### ",
            "##  ",
            "#   "}},
    // IdPinHorz: the needle points left
    {1, 1, {"   #    ",
            "   #   #",
            "   #####",
            "########",
            "   #####",
            "   #   #",
            "   #    "}},
    // IdPinVert: the needle points down
    {1, 1, {" ##### ",
            "  ###  ",
            "  ###  ",
            "  ###  ",
            "#######",
            "   #   ",
            "   #   ",
            "   #   "}},
    // IdArrowLeftLarge
    {2, 1, {"   #",
            "  ##",
            " ###",
            "####",
            " ###",
            "  ##",
            "   #"}},
    // IdArrowFirst
    {1, 1, {"#    #",
            "#   ##",
            "#  ###",
            "# ####",
            "#  ###",
            "#   ##",
            "#    #"}},
    // IdArrowLast
    {2, 1, {"#    #",
            "##   #",
            "###  #",
            "#### #",
            "###  #",
            "##   #",
            "#    #"}},
    // IdArrowRightTab3d
    {2, 0, {"#    ",
            "##   ",
            "###  ",
            "#### ",
            "#####",
            "#### ",
            "###  ",
            "##   ",
            "#    "}},
    // IdArrowLeftTab3d
    {2, 0, {"    #",
            "   ##",
            "  ###",
            " ####",
            "#####",
            " ####",
            "  ###",
            "   ##",
            "    #"}},
    // IdArrowRightDsbldTab3d: only the outline
    {2, 0, {"#    ",
            "##   ",
            "# #  ",
            "#  # ",
            "#   #",
            "#  # ",
            "# #  ",
            "##   ",
            "#    "}},
    // IdArrowLeftDsbldTab3d
    {2, 0, {"    #",
            "   ##",
            "  # #",
            " #  #",
            "#   #",
            " #  #",
            "  # #",
            "   ##",
            "    #"}},
    // IdArrowUpLarge
    {0, 2, {"    #    ",
            "   ###   ",
            "  #####  ",
            " ####### ",
            "#########"}},
    // IdArrowPageLeft
    {2, 2, {"  # #",
            " # # ",
            "# #  ",
            " # # ",
            "  # #"}},
    // IdArrowPageRight
    {2, 2, {"# #  ",
            " # # ",
            "  # #",
            " # # ",
            "# #  "}},
    // IdArrowBack
    {0, 0, {"    #   ",
            "   ##   ",
            "  ###   ",
            " #######",
            "########",
            " #######",
            "  ###   ",
            "   ##   ",
            "    #   "}},
    // IdArrowForward
    {1, 0, {"   #    ",
            "   ##   ",
            "   ###  ",
            "####### ",
            "########",
            "####### ",
            "   ###  ",
            "   ##   ",
            "   #    "}},
    // IdCustomizeArrowDown
    {2, 2, {"#####",
            "     ",
            "     ",
            "#####",
            " ### ",
            "  #  "}},
    // IdCustomizeArrowLeft
    {2, 2, {"  #  #",
            " ##  #",
            "###  #",
            " ##  #",
            "  #  #"}},
    // IdCustomizeMoreButtonsHorz
    {2, 3, {"#  # ",
            " #  #",
            "#  # "}},
    // IdCustomizeMoreButtonsVert
    {3, 3, {"# #",
            " # ",
            "   ",
            "# #",
            " # "}},
    // IdCustomizeArrowDownBold
    {1, 1, {"#######",
            "#######",
            "       ",
            "#######",
            " ##### ",
            "  ###  ",
            "   #   "}},
    // IdCloseBold
    {1, 1, {"##    ##",
            "###  ###",
            " ###### ",
            "  ####  ",
            "  ####  ",
            " ###### ",
            "###  ###",
            "##    ##"}},
    // IdLaunchArrow: from a corner to the lower right
    {1, 1, {"####   ",
            "#      ",
            "# #   #",
            "#  #  #",
            "    # #",
            "     ##",
            "  #####"}},
};
constexpr int kSignCount = sizeof(kSigns) / sizeof(kSigns[0]);
static_assert(kSignCount == 36, "CMenuImages::IMAGES_IDS");

}  // namespace openmfc::detail::menu_images
