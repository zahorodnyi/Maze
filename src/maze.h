#include <string>
#include <vector>

struct Pos {
    int y{0}, x{0};
};

class MazeGenerator {
private:
    static constexpr char WALL   = '#';
    static constexpr char OPEN   = '.';
    static constexpr char ENTR   = 'E';
    static constexpr char EXIT   = 'X';
    static constexpr char TREAS  = '$';
    static constexpr char TRAP   = 'T';

    std::vector<std::string> grid;
    int width{0}, height{0};
    double generationRule{0.8};
    double minRule{0};
    double maxRule{1};
    bool ruleUsing[12] = {false};

    Pos generateStartPos{0, 0};
    Pos entrancePos{0, 0};
    Pos exitPos{0, 0};
    Pos treasurePos{0, 0};

public:
    MazeGenerator(int width, int height);

    void setRuleFixed(double p);
    void setRuleRange(double minP, double maxP);
    void generate();
    void addEntranceExit();
    void addTreasure();
    void addTraps(int count);
    void print() const;

    bool inside(int y, int x) const {return y > 0 && x > 0 && x < (width - 1) && y < (height - 1);}
    int rows() const noexcept { return height; }
    int cols() const noexcept { return width; }
    const std::vector<std::string>& getGrid() const noexcept { return grid; }

};