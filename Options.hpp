#include <iostream>

struct IPositions {
    int x = 0;
    int y = 0;
    int z = 0;
};

namespace FunctionOpener {

    void OpenedWindow();
};

namespace UIChangeds {

    class UsersChanged {

        public:

            UsersChanged() {

                std::cout << "Opened Window" << std::endl;
            }

            static bool isShowing()  {

                return true;
            }
    };
}