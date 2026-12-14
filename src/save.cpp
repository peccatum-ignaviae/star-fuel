#include "save.h"
#include <fstream>

int loadBestScore()
{
    std::ifstream in(SAVE_FILE);
    int best = 0;
    in >> best;
    return best;
}

void saveBestScore(int best)
{
    std::ofstream out(SAVE_FILE);
    out << best;
}