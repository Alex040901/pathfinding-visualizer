#include <SFML/Graphics.hpp>
#include<iostream>
#include<queue>
#include<stack>
#include<vector>
#include<functional>
#include<utility>
#include<chrono>
#include<climits>
#include<cstdlib>

using namespace std;

// Constantes a usar en el desasrrollo
const int FILAS = 20;
const int COLUMNAS = 20;
const float CELL_SIZE = 30.f;
const int WINDOW_WIDTH = 1080;
const int WINDOW_HEIGHT = 720;
const float OFFSET_X = (WINDOW_WIDTH - COLUMNAS * CELL_SIZE) / 2.f;
const float OFFSET_Y = (WINDOW_HEIGHT - FILAS * CELL_SIZE) / 2.f;

enum class CellState{
    Empty,
    Start,
    End,
    Wall,
    Visited,
    Path,
    Terrain
};

enum class EditMode{
    Wall,
    Start,
    End,
    Terrain
};

enum class TerrainType{
    Normal = 1,
    Arena = 3,
    Agua = 5,
    Montania = 10
};

enum class Algorithm{
    BFS,
    DFS,
    Dijkstra,
    Astar
};

struct AlgorithmButtons{
    sf::RectangleShape bfs;
    sf::RectangleShape dfs;
    sf::RectangleShape dijkstra;
    sf::RectangleShape astar;
};

struct EditorState{
    bool drawingObstacles = false;
    EditMode currentMode = EditMode::Wall;
};

struct PathfindingData{
    bool found = false;
    int endRow = -1;
    int endCol = -1;
    int startRow = -1;
    int startCol = -1;
    std::pair<int, int> padre[FILAS][COLUMNAS];
};

struct BFSState{
    std::queue<std::pair<int, int>> cola;
    bool visited[FILAS][COLUMNAS]{};
    bool running = false;
    bool startFound = false;
    bool endFound = false;
    PathfindingData data;
};

struct DFSState{
    std::stack<std:: pair<int, int>> pila;
    bool visited[FILAS][COLUMNAS]{};
    bool running = false;
    bool startFound = false;
    bool endFound = false;
    PathfindingData data;
    
};

struct DijkstraState{
    std::priority_queue
    <std::pair<int, std::pair<int, int>>, // element type
    std::vector<std::pair<int, std::pair<int, int>>>, // container
    std::greater<std::pair<int, std::pair<int, int>>>> // comparator
    priorityQueue;    
    bool running = false;
    int distancia[FILAS][COLUMNAS];
    bool visited[FILAS][COLUMNAS]{};
    TerrainType terrain[FILAS][COLUMNAS]{};
    int costoActual = 0;
    int costoTotal = 0;
    int nodosExplorados = 0;
    double tiempoEjecucion = 0.0;
    bool startFound = false;
    bool endFound = false;
    std::chrono::high_resolution_clock::time_point startTime;
    PathfindingData data;
};

struct AStarState{
    std::priority_queue
    <std::pair<int, std::pair<int, int>>, // element type
    std::vector<std::pair<int, std::pair<int, int>>>, // container
    std::greater<std::pair<int, std::pair<int, int>>>> // comparator
    priorityQueue;
    bool running = false;
    int gCost[FILAS][COLUMNAS];
    bool visited[FILAS][COLUMNAS]{};
    int costoTotal = 0;
    TerrainType terrain[FILAS][COLUMNAS]{};
    int nodosExplorados = 0;
    double tiempoEjecucion = 0.0;
    bool startFound = false;
    bool endFound = false;
    std::chrono::high_resolution_clock::time_point startTime;
    PathfindingData data;
};

EditorState editor;

CellState grid[FILAS][COLUMNAS]{};

int heuristica(const AStarState& astar, int fila, int columna){
    return abs(fila - astar.data.endRow) + abs(columna - astar.data.endCol);
}

bool initializeAStar(AStarState& astar){
    while(!astar.priorityQueue.empty()){
        astar.priorityQueue.pop();
    }

    astar.tiempoEjecucion = 0.0;
    astar.startTime = std::chrono::high_resolution_clock::now();
    astar.running = false;
    astar.data.found = false;
    astar.data.endRow = -1;
    astar.data.endCol = -1;
    astar.data.startRow = -1;
    astar.data.startCol = -1;
    astar.startFound = false;
    astar.endFound = false;
    astar.nodosExplorados = 0;
    astar.costoTotal = 0;

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            astar.gCost[i][j] = INT_MAX;
            astar.visited[i][j] = false;
        }
    }

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            if(grid[i][j] == CellState::Start){
                astar.startFound = true;
                astar.data.startRow = i;
                astar.data.startCol = j;
                astar.gCost[i][j] = 0;
            }

            if(grid[i][j] == CellState::End){
                astar.endFound = true;
                astar.data.endRow = i;
                astar.data.endCol = j;
            }
        }
    }

    if(astar.startFound && astar.endFound){
        astar.priorityQueue.push({heuristica(astar, astar.data.startRow, astar.data.startCol), {astar.data.startRow, astar.data.startCol}});
        astar.running = true;
        return true;
    }else{
        std::cout<<"Debes marcar un Start y End para continuar"<<std::endl;
        return false;
    }
}

bool initializeDijkstra(DijkstraState& dijkstra){
    while(!dijkstra.priorityQueue.empty()){
        dijkstra.priorityQueue.pop();
    }

    dijkstra.tiempoEjecucion = 0.0;
    dijkstra.startTime = std::chrono::high_resolution_clock::now();
    dijkstra.nodosExplorados = 0;
    dijkstra.running = false;
    dijkstra.data.found = false;
    dijkstra.data.endRow = -1;
    dijkstra.data.endCol = -1;
    dijkstra.data.startRow = -1;
    dijkstra.data.startCol = -1;
    dijkstra.startFound = false;
    dijkstra.endFound = false;

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            dijkstra.distancia[i][j] = INT_MAX;
            dijkstra.visited[i][j] = false;
        }
    }

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            if(grid[i][j] == CellState::Start){
                dijkstra.startFound = true;
                dijkstra.distancia[i][j] = 0;
                dijkstra.priorityQueue.push({0, {i, j}});
                dijkstra.data.startRow = i;
                dijkstra.data.startCol = j;
            }
            if(grid[i][j] == CellState::End){
                dijkstra.endFound = true;
                dijkstra.data.endRow = i;
                dijkstra.data.endCol = j;
            }    
            }
        }
        if(dijkstra.startFound && dijkstra.endFound){
            dijkstra.running = true;
            return true;
        }else{
            std::cout<<"Debes colocar un Start y End antes de ejecutar Dijkstra"<<std::endl;
            return false;
        }
    }

void initializeTerrain(DijkstraState& dijkstra){
    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            dijkstra.terrain[i][j] = TerrainType::Normal;
        }
    }
}

void initializeTerrain(AStarState& astar){
    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            astar.terrain[i][j] = TerrainType::Normal;
        }
    }
}

void setTerrain(DijkstraState& dijkstra, int fila, int columna, TerrainType terrain){
    if(grid[fila][columna] == CellState::Empty ){
        dijkstra.terrain[fila][columna] = terrain;
    }
}

bool initializeBFS(BFSState& bfs){
    while(!bfs.cola.empty()){
        bfs.cola.pop();
    }

    bfs.running = false;
    bfs.data.found = false;
    bfs.startFound = false;
    bfs.endFound = false;

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
        bfs.visited[i][j] = false;
        if(grid[i][j] == CellState::Start ){
            bfs.startFound = true;
            bfs.cola.push({i, j});
            bfs.visited[i][j] = true;
            }
        if(grid[i][j] == CellState::End ){
            bfs.endFound = true;
            bfs.data.endRow = i;
            bfs.data.endCol = j;
            
        }
        }
    }
    if(bfs.startFound && bfs.endFound){
            bfs.running = true;
            return true;
        }
    else{
    std::cout<<"Debes colocar un Start y End antes de ejecutar BFS"<<std::endl;
    return false;
}
    }

bool initializeDFS(DFSState& dfs){
    // Mientras la pila no este vacia, eliminamos el elemento de arriba
    while(!dfs.pila.empty()){
        dfs.pila.pop();
    }

    dfs.running = false;
    dfs.startFound = false;
    dfs.data.found = false;
    dfs.endFound = false;

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            dfs.visited[i][j] = false;
            if(grid[i][j] == CellState::Start){
                dfs.startFound = true;
                dfs.pila.push({i, j});
                dfs.visited[i][j] = true;
            }

            if(grid[i][j] == CellState::End){
                dfs.endFound = true;
                dfs.data.endRow = i;
                dfs.data.endCol = j;
            }
        }
    }

    if(dfs.startFound && dfs.endFound){
        dfs.running = true;
        return true;
    }else{
        std::cout<<"Debes agregar un punto Start y End para continuar..."<<std::endl;
        return false;
    }

}

void removePreviousState(CellState state){
    // Recorrer la matriz
    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            if(grid[i][j] == state){
                grid[i][j] = CellState::Empty;
            }
        }
    }
}

void cancelAllSearches(BFSState& bfs, DFSState& dfs, DijkstraState& dijkstra, AStarState& astar){
    bfs.running = false;
    dfs.running = false;
    dijkstra.running = false;
    astar.running = false;
    removePreviousState(CellState::Visited);
    removePreviousState(CellState::Path);

    while(!bfs.cola.empty()) bfs.cola.pop();
    while(!dfs.pila.empty()) dfs.pila.pop();
    while(!dijkstra.priorityQueue.empty()) dijkstra.priorityQueue.pop();
    while(!astar.priorityQueue.empty()) astar.priorityQueue.pop();
}

void reconstructPath(PathfindingData& data){
    if(data.found){
    int filaActual = data.endRow;
    int columnaActual = data.endCol;

    while(grid[filaActual][columnaActual] != CellState::Start){
        std::pair<int, int> temp = data.padre[filaActual][columnaActual];
        if(grid[filaActual][columnaActual] != CellState::End){
        grid[filaActual][columnaActual] = CellState::Path;
        }
        filaActual = temp.first;
        columnaActual = temp.second;
    }
    }
}
    
void drawGrid(sf::RenderWindow& ventana, DijkstraState& dijkstra){
    sf::RectangleShape rectangle({CELL_SIZE, CELL_SIZE});
    rectangle.setFillColor(sf::Color::White);
    rectangle.setOutlineThickness(1.f);
    rectangle.setOutlineColor(sf::Color(0, 0, 0));

    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            
            float x=j*CELL_SIZE;
            float y=i*CELL_SIZE;
            
            rectangle.setPosition({ x + OFFSET_X, y + OFFSET_Y });

            switch(grid[i][j]){
                case CellState::Empty:
                rectangle.setFillColor(sf::Color::White);
                break;
                
                case CellState::Start:
                rectangle.setFillColor(sf::Color::Green);
                break;

                case CellState::End:
                rectangle.setFillColor(sf::Color::Red);
                break;

                case CellState::Visited:
                rectangle.setFillColor(sf::Color::Yellow);
                break;

                case CellState::Wall:
                rectangle.setFillColor(sf::Color::Black);
                break;

                case CellState::Path:
                rectangle.setFillColor(sf::Color::Blue);
                break;

                case CellState::Terrain:
                    switch(dijkstra.terrain[i][j]){
                        case TerrainType::Normal:
                        rectangle.setFillColor(sf::Color(128, 128, 128));
                        break;

                        case TerrainType::Arena:
                        rectangle.setFillColor(sf::Color(210, 166, 121));
                        break;

                        case TerrainType::Agua:
                        rectangle.setFillColor(sf::Color(0, 191, 196));
                        break;

                        case TerrainType::Montania:
                        rectangle.setFillColor(sf::Color(139, 90, 43));
                        break;
                    }
                    break;
            }
            ventana.draw(rectangle);
        }

    }
}

void clearGrid(){
    removePreviousState(CellState::Path);
    removePreviousState(CellState::Visited);
    removePreviousState(CellState::Wall);  
    removePreviousState(CellState::Terrain);
    removePreviousState(CellState::Start);
    removePreviousState(CellState::End);
    editor.drawingObstacles = false;
}

void centrarTexto(sf::Text& texto, const sf::RectangleShape& boton){
    sf::FloatRect bounds = texto.getLocalBounds();

    texto.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    texto.setPosition({
        boton.getPosition().x + boton.getSize().x / 2.f,
        boton.getPosition().y + boton.getSize().y / 2.f
    });
    }

void drawUI(sf::RenderWindow& ventana, const EditorState& editor, sf::Font& font, Algorithm selectedAlgorithm, AlgorithmButtons& botones, const DijkstraState& dijkstra, const AStarState& astar){    
    botones.bfs.setSize({100, 40});
    botones.bfs.setPosition({5, 5});
    botones.bfs.setFillColor(sf::Color(60, 60, 60));

    botones.dfs.setSize({100, 40});
    botones.dfs.setPosition({5, 55});
    botones.dfs.setFillColor(sf::Color(60, 60, 60));

    botones.dijkstra.setSize({100, 40});
    botones.dijkstra.setPosition({5, 105});
    botones.dijkstra.setFillColor(sf::Color(60, 60, 60));


    botones.astar.setSize({100, 40});
    botones.astar.setPosition({5, 155});
    botones.astar.setFillColor(sf::Color(60, 60, 60));

    sf::Text texto(font);
    sf::Text texto2(font);
    sf::Text texto3(font);

    sf::RectangleShape panel({210.f, 150.f});
    panel.setPosition({850.f, 250.f});
    panel.setFillColor(sf::Color(40, 40, 40));
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(sf::Color(100, 100, 100));

    sf::Text estadisticas(font);
    estadisticas.setCharacterSize(15);
    estadisticas.setFillColor(sf::Color::White);
    estadisticas.setPosition({865.f, 265.f});

    switch(selectedAlgorithm){

    case Algorithm::Dijkstra: {
        string estado;

        if(dijkstra.running)
            estado = "Buscando...";
        else if(dijkstra.data.found)
            estado = "Ruta encontrada";
        else if(dijkstra.nodosExplorados > 0)
            estado = "Sin ruta";
        else
            estado = "Sin ejecutar";

        estadisticas.setString(
            "DIJKSTRA\n" + estado +
            "\n\nCosto: " + std::to_string(dijkstra.costoTotal) +
            "\nNodos: " + std::to_string(dijkstra.nodosExplorados) +
            "\nTiempo: " + std::to_string(dijkstra.tiempoEjecucion) + " ms"
        );
        break;
    }

    case Algorithm::Astar: {
        string estado;

        if(astar.running)
            estado = "Buscando...";
        else if(astar.data.found)
            estado = "Ruta encontrada";
        else if(astar.nodosExplorados > 0)
            estado = "Sin ruta";
        else
            estado = "Sin ejecutar";

        estadisticas.setString(
            "A*\n" + estado +
            "\n\nCosto: " + std::to_string(astar.costoTotal) +
            "\nNodos: " + std::to_string(astar.nodosExplorados) +
            "\nTiempo: " + std::to_string(astar.tiempoEjecucion) + " ms"
        );
        break;
    }

    default:
        estadisticas.setString("Estadisticas\n\nNo disponibles");
        break;
}

    sf::Text textoBFS(font);
    sf::Text textoDFS(font);
    sf::Text textoDijkstra(font);
    sf::Text textoAstar(font);

    textoBFS.setString("BFS");
    textoBFS.setCharacterSize(16);
    textoBFS.setFillColor(sf::Color::White);
    centrarTexto(textoBFS, botones.bfs);

    textoDFS.setString("DFS");
    textoDFS.setCharacterSize(16);
    textoDFS.setFillColor(sf::Color::White);
    centrarTexto(textoDFS, botones.dfs);

    textoDijkstra.setString("DIJKSTRA");
    textoDijkstra.setCharacterSize(16);
    textoDijkstra.setFillColor(sf::Color::White);
    centrarTexto(textoDijkstra, botones.dijkstra);

    textoAstar.setString("A*");
    textoAstar.setCharacterSize(16);
    textoAstar.setFillColor(sf::Color::White);
    centrarTexto(textoAstar, botones.astar);

    texto.setString("PATHFINDING VISUALIZER");
    texto.setCharacterSize(28);
    texto.setFillColor(sf::Color::White);
    texto.setPosition({380, 15});

    texto2.setCharacterSize(15);
    texto2.setPosition({480, 690});
    texto2.setFillColor(sf::Color::White);

    texto3.setCharacterSize(15);
    texto3.setString("1: WALL | 2: START | 3: END | 4: TERRAIN | C: CLEAR");
    texto3.setPosition({380, 660});
    texto3.setFillColor(sf::Color::White);

    switch(editor.currentMode){
        case EditMode::Wall:
        texto2.setString("WALL MODE");
        break;

        case EditMode::Start:
        texto2.setString("START MODE");
        break;

        case EditMode::End:
        texto2.setString("END MODE");
        break;

        case EditMode::Terrain:
        texto2.setString("TERRAIN MODE");
        break;
 
    }

    switch(selectedAlgorithm){
        case Algorithm::BFS:
        botones.bfs.setFillColor(sf::Color::Blue);
        break;

        case Algorithm::DFS:
        botones.dfs.setFillColor(sf::Color::Blue);
        break;

        case Algorithm::Dijkstra:
        botones.dijkstra.setFillColor(sf::Color::Blue);
        break;

        case Algorithm::Astar:
        botones.astar.setFillColor(sf::Color::Blue);
        break;
    }

    ventana.draw(texto);
    ventana.draw(texto2);
    ventana.draw(texto3);

    ventana.draw(botones.bfs);
    ventana.draw(botones.dfs);
    ventana.draw(botones.dijkstra);
    ventana.draw(botones.astar);

    ventana.draw(textoBFS);
    ventana.draw(textoDFS);
    ventana.draw(textoDijkstra);
    ventana.draw(textoAstar);

    ventana.draw(panel);
    ventana.draw(estadisticas);
}

void updateDFS(DFSState& dfs){
    if(!dfs.running){
        return;
    }

    if(dfs.pila.empty()){
        dfs.running = false;
        return;
    }

    std::pair<int, int> actual = dfs.pila.top();
    dfs.pila.pop();

    int filaActual = actual.first;
    int columnaActual = actual.second;

    if(grid[filaActual][columnaActual] == CellState::Empty){
        grid[filaActual][columnaActual] = CellState::Visited;
    }

    int df[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    for(int i=0; i<4; i++){

        int nuevaFila = filaActual + df[i];
        int nuevaColumna = columnaActual + dc[i];
        
        if(nuevaFila>=0 && nuevaFila<FILAS && nuevaColumna>=0 && nuevaColumna<COLUMNAS){
            if(grid[nuevaFila][nuevaColumna] != CellState::Wall && !dfs.visited[nuevaFila][nuevaColumna]){
                dfs.visited[nuevaFila][nuevaColumna] = true;
                
                dfs.data.padre[nuevaFila][nuevaColumna] = actual;

                if(grid[nuevaFila][nuevaColumna] == CellState::End){
                dfs.data.found = true;
                dfs.running = false;
                reconstructPath(dfs.data);
                break;
            }else{
                dfs.pila.push({nuevaFila, nuevaColumna});
            }
        }   
        }
    }
}

void updateBFS(BFSState& bfs){
        
    if(!bfs.running){
        return;
    }
    if(bfs.cola.empty()){
        bfs.running = false;
        return;
    }

    std::pair<int, int> actual = bfs.cola.front();
    bfs.cola.pop();
    int filaActual = actual.first;
    int columnaActual = actual.second;
    if(grid[filaActual][columnaActual] == CellState::Empty){
        grid[filaActual][columnaActual] = CellState::Visited;
    }
    int df[4] = {0, 0, 1, -1}; 
    int dc[4] = {1, -1, 0, 0};

    for(int i=0; i<4; i++){
        int nuevaFila = filaActual + df[i];
        int nuevaColumna = columnaActual + dc[i];

        if(nuevaFila>=0 && nuevaFila<FILAS && nuevaColumna>=0 && nuevaColumna<COLUMNAS){
            if(grid[nuevaFila][nuevaColumna] != CellState::Wall && !bfs.visited[nuevaFila][nuevaColumna]){
                bfs.visited[nuevaFila][nuevaColumna] = true;

                bfs.data.padre[nuevaFila][nuevaColumna] = actual;
                if(grid[nuevaFila][nuevaColumna] == CellState::End){
                    bfs.data.found = true;
                    bfs.running = false;
                    reconstructPath(bfs.data);
                    break;
                }else{  
                    bfs.cola.push({nuevaFila, nuevaColumna});
                }
                
            }
        }
    }
}

void updateDijkstra(DijkstraState& dijkstra){
    if(!dijkstra.running){
        return;
    }
    
    if(dijkstra.priorityQueue.empty()){
        dijkstra.running = false;
        return;
    }

    std::pair<int, std::pair<int, int>> actual = dijkstra.priorityQueue.top();
    dijkstra.priorityQueue.pop();
    int filaActual = actual.second.first;
    int columnaActual = actual.second.second;

    if(dijkstra.distancia[filaActual][columnaActual]<actual.first){
        return;
    }

    if(dijkstra.visited[filaActual][columnaActual]){
        return;
    }
    dijkstra.visited[filaActual][columnaActual] = true;
    dijkstra.nodosExplorados++;

    dijkstra.costoActual = actual.first;

    if(grid[filaActual][columnaActual] != CellState::Start && grid[filaActual][columnaActual] != CellState::End
        && grid[filaActual][columnaActual] != CellState::Terrain){
        grid[filaActual][columnaActual] = CellState::Visited;
    }

    if(actual.second.first == dijkstra.data.endRow && actual.second.second == dijkstra.data.endCol){
        dijkstra.data.found = true;
        dijkstra.costoTotal = dijkstra.distancia[filaActual][columnaActual];

        auto endTime = std::chrono::high_resolution_clock::now();

        dijkstra.tiempoEjecucion = std::chrono::duration<double, std::milli>(endTime - dijkstra.startTime).count();
        dijkstra.running = false;

        reconstructPath(dijkstra.data);
        return;
    }

    int df[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    for(int i=0; i<4; i++){
        int nuevaFila = filaActual + df[i];
        int nuevaColumna = columnaActual + dc[i];

        if(nuevaFila>=0 && nuevaFila<FILAS && nuevaColumna>=0 && nuevaColumna<COLUMNAS){
            if(grid[nuevaFila][nuevaColumna] != CellState::Wall){
                
                int terrainCost = static_cast<int>(dijkstra.terrain[nuevaFila][nuevaColumna]);

                int tentative_cost = actual.first + terrainCost;

                if(tentative_cost<dijkstra.distancia[nuevaFila][nuevaColumna]){
                    dijkstra.distancia[nuevaFila][nuevaColumna] = tentative_cost;

                    dijkstra.data.padre[nuevaFila][nuevaColumna] = {filaActual, columnaActual};

                    dijkstra.priorityQueue.push({tentative_cost, {nuevaFila, nuevaColumna}});
                }
            }
        }
    }
}

void updateAStar(AStarState& astar){
    if(!astar.running){
        return;
    }

    if(astar.priorityQueue.empty()){
        astar.running = false;
        return;
    }

    std::pair<int, std::pair<int, int>> actual = astar.priorityQueue.top();
    astar.priorityQueue.pop();
    int filaActual = actual.second.first;
    int columnaActual = actual.second.second;

    if(astar.visited[filaActual][columnaActual]){ 
        return;
    }

    astar.visited[filaActual][columnaActual] = true;
    astar.nodosExplorados++;

    if(grid[filaActual][columnaActual] == CellState::Empty){
        grid[filaActual][columnaActual] = CellState::Visited;
    }
    
    if(filaActual == astar.data.endRow && columnaActual == astar.data.endCol){
        astar.data.found = true;
        astar.costoTotal = astar.gCost[filaActual][columnaActual];
        auto endTime = std::chrono::high_resolution_clock::now();
        
        astar.tiempoEjecucion = std::chrono::duration<double, std::milli>(endTime - astar.startTime).count();

        astar.running = false;
        reconstructPath(astar.data);
        return;
    }

    int df[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};

    for(int i=0; i<4; i++){
        int nuevaFila = filaActual + df[i];
        int nuevaColumna = columnaActual + dc[i];

        if(nuevaFila >= 0 && nuevaFila < FILAS && nuevaColumna >= 0 && nuevaColumna < COLUMNAS){
            if(grid[nuevaFila][nuevaColumna] != CellState::Wall){

                int terrainCost = static_cast<int>(astar.terrain[nuevaFila][nuevaColumna]);

                int tentative_cost = astar.gCost[filaActual][columnaActual] + terrainCost;
                
                if(tentative_cost < astar.gCost[nuevaFila][nuevaColumna]){
                    astar.gCost[nuevaFila][nuevaColumna] = tentative_cost;

                    astar.data.padre[nuevaFila][nuevaColumna] = {filaActual, columnaActual};

                    int h = heuristica(astar, nuevaFila, nuevaColumna);

                    int f = tentative_cost + h;
                    
                    astar.priorityQueue.push({f, {nuevaFila, nuevaColumna}});
                }
            }
        }
    }
}

int main(){
    sf::RenderWindow ventana(
        sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }),
        "Pathfinding Visualizer"
    );

    BFSState bfs;
    DFSState dfs;
    DijkstraState dijkstra;
    AStarState astar;
    AlgorithmButtons botones;

    Algorithm selectedAlgorithm = Algorithm::BFS;

    initializeTerrain(dijkstra);
    initializeTerrain(astar);
    TerrainType selectedTerrain = TerrainType::Normal;       
    sf::Font font;

    if(font.openFromFile("assets/Roboto.ttf")){
        std::cout<<"Archivo abierto correctamente"<<std::endl;
    }

    while (ventana.isOpen()){
        while (const auto evento = ventana.pollEvent()){
            if (evento->is<sf::Event::Closed>())
                ventana.close();

            if(const auto* click = evento->getIf<sf::Event::MouseButtonPressed>()){
                if(click->button == sf::Mouse::Button::Left){
                    editor.drawingObstacles = true;

                    int mouseX = click->position.x;
                    int mouseY = click->position.y;

                    int columna = static_cast<int>((mouseX - OFFSET_X) / CELL_SIZE);
                    int fila = static_cast<int>((mouseY - OFFSET_Y) / CELL_SIZE);

                    if(fila>=0 && fila<FILAS && columna>=0 && columna<COLUMNAS){
                        switch(editor.currentMode){
                            case EditMode::Wall:
                                if(grid[fila][columna] == CellState:: Empty || grid[fila][columna] == CellState:: Wall){

                                    if(grid[fila][columna] == CellState:: Empty){
                                        grid[fila][columna] = CellState:: Wall;
                                    }
                                    else{ 
                                        grid[fila][columna] = CellState:: Empty;
                                    }
                                }
                                break;
                            
                            case EditMode::Start:
                            if(grid[fila][columna] == CellState::Empty || grid[fila][columna] == CellState::Start){
                                if(grid[fila][columna] == CellState::Empty){
                                    removePreviousState(CellState::Start);
                                    grid[fila][columna] = CellState::Start;
                                }else{ 
                                    grid[fila][columna] = CellState::Empty;
                                }
                            }
                            break;

                            case EditMode::End:
                            if(grid[fila][columna] == CellState::Empty || grid[fila][columna] == CellState::End){
                                if(grid[fila][columna] == CellState::Empty){
                                    removePreviousState(CellState::End);
                                    grid[fila][columna] = CellState::End;
                                }else{ 
                                    grid[fila][columna] = CellState::Empty;
                                }
                            }
                            break;

                            case EditMode::Terrain:
                            if(grid[fila][columna] == CellState::Empty || grid[fila][columna] == CellState::Terrain){

                                if(grid[fila][columna] == CellState::Empty){
                                setTerrain(dijkstra, fila, columna, selectedTerrain);
                                astar.terrain[fila][columna] = selectedTerrain;
                                grid[fila][columna] = CellState::Terrain;
                                
                                }else{
                                    grid[fila][columna] = CellState::Empty;
                                    dijkstra.terrain[fila][columna] = TerrainType::Normal;
                                    astar.terrain[fila][columna] = TerrainType::Normal;
                                }
                            }
                            break;
                    }
                }
            }
                            if(const auto* clicked = evento->getIf<sf::Event::MouseButtonPressed>()){
                                if(clicked->button == sf::Mouse::Button::Left){
                                    int mouseX = clicked->position.x;
                                    int mouseY = clicked->position.y;

                                if(botones.bfs.getGlobalBounds().contains({static_cast<float>(mouseX), static_cast<float>(mouseY)})){
                                    cancelAllSearches(bfs, dfs, dijkstra, astar); 
                                    selectedAlgorithm = Algorithm::BFS;
                                }

                                else if(botones.dfs.getGlobalBounds().contains({static_cast<float>(mouseX), static_cast<float>(mouseY)})){
                                    cancelAllSearches(bfs, dfs, dijkstra, astar);
                                    selectedAlgorithm = Algorithm::DFS;
                                }

                                else if(botones.dijkstra.getGlobalBounds().contains({static_cast<float>(mouseX), static_cast<float>(mouseY)})){
                                    cancelAllSearches(bfs, dfs, dijkstra, astar);
                                    selectedAlgorithm = Algorithm::Dijkstra;
                                }

                                else if(botones.astar.getGlobalBounds().contains({static_cast<float>(mouseX), static_cast<float>(mouseY)})){
                                    cancelAllSearches(bfs, dfs, dijkstra, astar);
                                    selectedAlgorithm = Algorithm::Astar;
                                }
                                }
                            }
            
        }
            if(const auto* release = evento->getIf<sf::Event::MouseButtonReleased>()){
                if(release->button == sf::Mouse::Button::Left){
                editor.drawingObstacles = false;
                }
            }

            if(const auto* moved = evento->getIf<sf::Event::MouseMoved>()){
                int mouseX = moved->position.x;
                int mouseY = moved->position.y;

                if(editor.drawingObstacles && (editor.currentMode == EditMode::Wall || editor.currentMode == EditMode::Terrain)){
                    int fila = static_cast<int>(((mouseY - OFFSET_Y) / CELL_SIZE));
                    int columna = static_cast<int>((mouseX - OFFSET_X)/ CELL_SIZE);

                    if(fila>=0 && fila<FILAS && columna>=0 && columna<COLUMNAS){
                        if(editor.currentMode == EditMode::Wall){
                            if(grid[fila][columna] == CellState::Empty){
                                grid[fila][columna] = CellState::Wall;
                            }
                    }

                    else if(editor.currentMode == EditMode::Terrain){
                        if(grid[fila][columna] == CellState::Empty){
                            setTerrain(dijkstra, fila, columna, selectedTerrain);
                            astar.terrain[fila][columna] = selectedTerrain;
                            grid[fila][columna] = CellState::Terrain;
                        }
                        
                    }
                }   
            }
        }

            if(const auto* key = evento->getIf<sf::Event::KeyPressed>()){
                switch(key->code){
                    case sf::Keyboard::Key::Num1:
                    editor.currentMode = EditMode::Wall;
                    break;

                    case sf::Keyboard::Key::Num2:
                    editor.currentMode = EditMode::Start;
                    break;

                    case sf::Keyboard::Key::Num3:
                    editor.currentMode = EditMode::End;
                    break;

                    case sf::Keyboard::Key::Num4:
                    editor.currentMode = EditMode::Terrain;
                    break;
                    
                    case sf::Keyboard::Key::C:
                    cancelAllSearches(bfs, dfs, dijkstra, astar);
                    clearGrid();
                    break;

                    case sf::Keyboard::Key::Space:
                        switch(selectedAlgorithm){
                            case Algorithm::BFS:
                            if(initializeBFS(bfs)){
                                std::cout<<"BFS listo"<<std::endl;
                            }
                            break;

                            case Algorithm::DFS:
                            if(initializeDFS(dfs)){
                                std::cout<<"DFS listo"<<std::endl;
                            }
                            break;

                            case Algorithm::Dijkstra:
                            if(initializeDijkstra(dijkstra)){
                                std::cout<<"Dijkstra listo"<<std::endl;
                            }
                            break;

                            case Algorithm::Astar:
                            if(initializeAStar(astar)){
                                std::cout<<"A* listo"<<std::endl;
                            }
                            break;
                        }
                }

                switch(key->code){
                    case sf::Keyboard::Key::N:
                    selectedTerrain = TerrainType::Normal;
                    break;

                    case sf::Keyboard::Key::A:
                    selectedTerrain = TerrainType::Arena;
                    break;

                    case sf::Keyboard::Key::W:
                    selectedTerrain = TerrainType::Agua;
                    break;

                    case sf::Keyboard::Key::M:
                    selectedTerrain = TerrainType::Montania;
                    break;
                }
            }
        }  
        ventana.clear(sf::Color::Black);
        drawUI(ventana, editor, font, selectedAlgorithm, botones, dijkstra, astar);

        switch(selectedAlgorithm){
            case Algorithm::BFS:
            updateBFS(bfs);
            break;

            case Algorithm::DFS:
            updateDFS(dfs);
            break;

            case Algorithm::Dijkstra:
            updateDijkstra(dijkstra);
            break;

            case Algorithm::Astar:
            updateAStar(astar);
            break;
        }
    
        drawGrid(ventana, dijkstra);
        ventana.display();
    }

    return 0;
}