#include "ModelProcessor.h"
#include <iostream>

#include <sstream>

#define LAYER_HEIGHT 4.0f
#define y_direction { 0.0f, 0.0f,1.0f }
   
int main() {
    MultiSTLManager manager;


    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 3.5, -16.5, 0, 1.0f, 800.0f, 300.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 14.5, -16.5, 0, 1.0f, 600.0f, 700.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 25.5, -16.5, 0, 1.0f, 600.0f, 300.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 36.5, -16.5, 0, 1.0f, 500.0f, 500.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);



    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 3.5, -5.5, 0, 1.0f, 800.0f, 500.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 14.5, -5.5, 0, 1.0f, 800.0f, 700.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 25.5, -5.5, 0, 1.0f, 800.0f, 700.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 36.5, -5.5, 0, 1.0f, 800.0f, 500.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);



    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 3.5, 6.5, 0, 1.0f, 500.0f, 500.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 14.5, 6.5, 0, 1.0f, 600.0f, 300.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 25.5, 6.5, 0, 1.0f, 600.0f, 700.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);
    manager.addModel("C:\\Users\\zzy\\Desktop\\零件1.stl", "1", 36.5, 6.5, 0, 1.0f, 800.0f, 300.0f, 0.1f, 0.0f, 67.0f, 0, 240.0f, 600.0f);



    std::vector<std::string> modelCommandFiles;
    std::vector<MultiSTLManager::ModelInfo> modelInfos;

    // 调整模型位置
    manager.adjustModelPosition(0, 0, 0, 0);

    float layerHeight = LAYER_HEIGHT;
    float directionVector[3] = y_direction;

    // 处理每个模型
    for (size_t i = 0; i < manager.getModelCount(); ++i) {
        std::ostringstream commandFileName;
        commandFileName << "C:\\output\\model_" << i << "_commands.txt";
        modelCommandFiles.push_back(commandFileName.str());
        modelInfos.push_back(manager.getModelInfo(i));
        ModelProcessor::processModel(manager, i, layerHeight, directionVector);
    }

    // 生成组合的命令文件，传递模型信息
    ModelProcessor::generateCombinedCommands(modelCommandFiles, "C:\\output\\combined_commands.txt", modelInfos);

    std::cout << "所有模型处理完成。请检查输出文件。" << std::endl;

    return 0;
}


