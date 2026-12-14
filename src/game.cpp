#include "game.h"
#include <random>

Game::Game(){
    std::random_device rd;
    rng.seed(rd());
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    isGameOver = false;
    score = 0;
    InitAudioDevice();
    music = LoadMusicStream("Sounds/soundtrack.mp3");
    //soundtrack = LoadMusicStream("Sounds/soundtrack.mp3");
    //SetMusicVolume(soundtrack,0.2f);
    SetMusicVolume(music,0.2f);
    PlayMusicStream(music);
    clearSound = LoadSound("Sounds/clear.mp3");
    rotateSound = LoadSound("Sounds/rotate_sound.mp3");
    hardDropSound = LoadSound("Sounds/hardDrop.mp3");
    moveSound = LoadSound("Sounds/moveSound.mp3");
    gameOverSound = LoadSound("Sounds/game_over.mp3");
}

Game::~Game(){


    UnloadSound(clearSound);
    UnloadSound(rotateSound);
    UnloadSound(hardDropSound);
    UnloadSound(moveSound);
    UnloadSound(gameOverSound);
    //acá cierro el audio device
    UnloadMusicStream(music);
    //UnloadMusicStream(soundtrack);
    CloseAudioDevice();

}

Block Game::GetRandomBlock(){

    if(blocks.empty()){
        blocks = GetAllBlocks();
    }

    std::uniform_int_distribution<int> dist(0, blocks.size() - 1);
    
    int randomIndex = dist(rng);

    Block block = blocks[randomIndex];

    blocks.erase(blocks.begin() + randomIndex);

    return block;

}


std::vector<Block> Game::GetAllBlocks()
{
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::Draw(){

    grid.Draw();
    currentBlock.Draw(11,11);

    switch(nextBlock.id){
        case 3: //iblock
            nextBlock.Draw(255,290);
            break;
        case 4://oblock
            nextBlock.Draw(255,280);
            break;
        default:
            nextBlock.Draw(270,270);
            break;
    }
    
}

void Game::HandleInput(){
    
    int keyPressed = GetKeyPressed();

    if((isGameOver && keyPressed != 0) || keyPressed == KEY_R){
        isGameOver = false;      
        Reset();
        // despues del reset q reinicie la música
        SeekMusicStream(music, 0.0f);     
        PlayMusicStream(music);
        return;
    }
    
    switch(keyPressed){
        case KEY_LEFT:
        case KEY_A:
            if(MoveBlockLeft()){
                PlaySound(moveSound);
            }
            break;
        case KEY_RIGHT:
        case KEY_D:
            if(MoveBlockRight()){
                PlaySound(moveSound);
            }
            break;
        case KEY_DOWN:
        case KEY_S:
            if(MoveBlockDown()){
                PlaySound(moveSound);
                UpdateScore(0,1);
            }
            break;
        case KEY_UP:
        case KEY_W:
            PlaySound(rotateSound);
            RotateBlock();
            break;
        case KEY_SPACE:
        case KEY_F:
            HardDrop();
            break;
        default:
            break;

    }
    
}

bool Game::MoveBlockLeft(){

    if(!isGameOver){
        currentBlock.Move(0,-1);
        
        if(isBlockOutside() || !BlockFits()){
            currentBlock.Move(0,1);
            return false;
        }
        return true;

    }
    return false;
    
}

bool Game::MoveBlockRight(){

    if(!isGameOver){
        currentBlock.Move(0, 1);
        
        if(isBlockOutside() || !BlockFits()){
            currentBlock.Move(0,-1);
            return false;
        }
        return true;

    }
    return false;
    
}

bool Game::MoveBlockDown(){

    if(!isGameOver){
        currentBlock.Move(1, 0);
        
        if(isBlockOutside() || !BlockFits()){
            currentBlock.Move(-1,0);
            LockBlock();
            PlaySound(hardDropSound);
            return false;
        }
     
        return true;

    }
    return false;
}

void Game::HardDrop(){
    int distanceRecorrida = 0;
    currentBlock.Move(1,0);
    while(!isBlockOutside() && BlockFits()){
        currentBlock.Move(1,0);
        distanceRecorrida++;
    }
    
    currentBlock.Move(-1,0);
    PlaySound(hardDropSound);
    LockBlock();
    UpdateScore(0, distanceRecorrida * 2);

}


void Game::RotateBlock(){ 
//quiero q el bloque O.id = 4 no rote
    if(!isGameOver){
        if(currentBlock.id == 4){
            return;
        }
        currentBlock.Rotate();

        if(isBlockOutside() || !BlockFits()){
            currentBlock.UndoRotation();
        }


    }
}

bool Game::isBlockOutside(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    
    for(Position item : tiles){
        if(grid.isCellOutside(item.row, item.column)){
            return true;
        }
        
    }
    return false;
}


void Game::LockBlock(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item : tiles){
        grid.grid[item.row][item.column] = currentBlock.id;
        
    }
    currentBlock = nextBlock;
    //si no encaja el bloque de ninguna manera gameove
    //despues el gameover va en todos los métodos q permiten q se mueva el bloque
    if(!BlockFits()){
        isGameOver = true;
        PlaySound(gameOverSound);
    }
    
    nextBlock = GetRandomBlock();
    int rowsCleared = grid.ClearFullRows();
    if(rowsCleared > 0){
        PlaySound(clearSound);
        UpdateScore(rowsCleared, 0);

    }
    
}

bool Game::BlockFits(){
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles){
        if(!grid.isCellEmpty(item.row, item.column)){
            return false;
            
        }
    }
    return true;
        
}

void Game::Reset(){

    grid.Initialize();

    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
    //SeekMusicStream(music,0.0f);
}

void Game::UpdateScore(int linesCleared, int movedDownPoints){

    if(linesCleared > 0){
        score += 100 + (linesCleared - 1) * 200; 
    }

    score += movedDownPoints;    

    //este swtich lo vi poco escalable, imagina elimino 4 líneas, tendría que crear otro case
    // ni q fuera undertalelw
    /*switch(linesCleared){
        case 1:
            score += 100;
            break;
        case 2:
            score += 200;
            break;
        case 3:
            score += 500;
            break;
        default:
            break;
    }*/


}