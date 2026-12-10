#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include "InputKeys.hpp"

namespace ui {
    template<typename ChoiceEnum>
    ChoiceEnum showMenu(const std::string& title, const std::vector<std::string>& options) {
        int selected = 0;
        int count = static_cast<int>(options.size());

        while (true) {
            system("cls");
            std::cout << title << "\n\n";

            for (int i = 0; i < count; ++i) {
                if (i == selected) {
                    std::cout << "  > " << options[i] << " <\n";
                } else {
                    std::cout << "    " << options[i] << "\n";
                }
            }
            std::cout << "\n(使用 ↑ ↓ 方向鍵移動，按 Enter 確認)";

            int ch = _getch();

            if (ch == key::Extended || ch == 0) {
                int arrow = _getch();
                if (arrow == key::Up) {
                    selected = (selected - 1 + count) % count;
                } else if (arrow == key::Down) {
                    selected = (selected + 1) % count;
                }
            } else if (ch == 'w' || ch == 'W') {
                selected = (selected - 1 + count) % count;
            } else if (ch == 's' || ch == 'S') {
                selected = (selected + 1) % count;
            } else if (ch == key::Enter) {
                return static_cast<ChoiceEnum>(selected);
            }
        }
    }

} // namespace ui