#include "creator.h"

int main() {
    engine::Creator::Init();
    engine::Creator("GLAB", 1920, 1280).Run();
    engine::Creator::Shutdown();
    return 0;
}
