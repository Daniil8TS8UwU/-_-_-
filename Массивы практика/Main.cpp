#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Индекс 0 - Самолет №1, индекс 1 - Самолет №2
    int mainTank[2] = { 300, 1000 };      // Емкость основного бака
    int tempTank[2] = { 0, 100 };        // Емкость сбрасываемого бака

    // Пределы веса для 3 категорий груза (в кг)
    int weightLimits[2][3] = 
    {
        {750, 1500, 2000},  // самолет №1
        {1000, 2000, 3000} // самолет №2
    };

    // Расход топлива (л/км) для соответствующих категорий
    int consumption[2][3] = 
    {
        {1, 4, 7},  // самолет №1
        {2, 4, 6}  // самолет №2
    };


    int planeNum;
    double distAB, distBC, weight;

    std::cout << "\n\t\t=={ ХАРАКТЕРИСТИКИ САМОЛЕТОВ }==\n";
    std::cout << "\n\n\tВыберите самолет (1 или 2) -- ";
    std::cin >> planeNum;

    if (planeNum < 1 || planeNum > 2) 
    {
        std::cout << "\n\tОшибка: неверный номер самолета!" << std::endl;
        return 0;
    }

    std::cout << "\n\n\t== Данные о самолете ==\n";
    std::cout << "\tВведите расстояние от A до B (км) -- ";
    std::cin >> distAB;
    std::cout << "\tВведите расстояние от B до C (км) -- ";
    std::cin >> distBC;
    std::cout << "\tВведите вес груза (кг): -- ";
    std::cin >> weight;

    int p = planeNum - 1;

    int rate = 0;
    for (int i = 0; i < 3; i++) 
    {
        if (weight <= weightLimits[p][i]) 
        {
            rate = consumption[p][i];
            break;
        }
    }

    
    if (rate == 0) 
    {
        std::cout << "\n\tОшибка: самолет не поднимает груз весом " << weight << " кг!" << std::endl;
        return 0;
    }

   
    int mTank = mainTank[p];
    int tTank = tempTank[p];
    int totalStartFuel = mTank + tTank; // Полный запас в точке A

    double needAB = distAB * rate; // Сколько нужно на путь A-B

    if (needAB > totalStartFuel) 
    {
        std::cout << "\n\tОшибка: невозможно долететь из пункта A в пункт B (не хватает топлива)!" << std::endl;
        return 0;
    }

    double remainAtB = totalStartFuel - needAB;
    double needBC = distBC * rate; // Сколько нужно на путь B-C

   
    double maxFuelAtB = (needAB >= tTank) ? mTank : remainAtB;

    if (needBC > maxFuelAtB) 
    {
        std::cout << "\n\tОшибка: невозможно долететь из пункта B в пункт C даже с дозаправкой!" << std::endl;
        return 0;
    }

   
    double refuel = needBC - remainAtB;
    if (refuel < 0) 
    {
        refuel = 0; 
    }
    std::cout << "\n\n\t== Итоги ==";
    std::cout << "\n\tМинимальное количество топлива для дозаправки в пункте B -- " << refuel << " л.\n\n\n" << std::endl;

    return 0;
}