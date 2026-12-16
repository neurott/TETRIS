#include "game.h"
#include <random>

Game::Game(){
    std::random_device rd;
    rng.seed(rd());
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    state = GameState::Playing;
    score = 0;
    InitAudioDevice();
    music = LoadMusicStream("Sounds/tetrisrap.mp3");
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

    if((state == GameState::GameOver && keyPressed != 0) || keyPressed == KEY_R){
        state = GameState::Playing;      
        Reset();
        // despues del reset q reinicie la música
        SeekMusicStream(music, 0.0f);     
        PlayMusicStream(music);
        return;
    }

    if(keyPressed == KEY_P){
        if(state == GameState::Playing){
            state = GameState::Paused;
            PauseMusicStream(music);
        }else if (state == GameState::Paused){
            state = GameState::Playing;
            ResumeMusicStream(music);
        }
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
            if(state == GameState::Playing){
                PlaySound(rotateSound);
                RotateBlock();
            }
                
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

    if(state == GameState::Playing){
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

    if(state == GameState::Playing){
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

    if(state == GameState::Playing){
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

    if(state == GameState::Playing){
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

}


void Game::RotateBlock(){ 
//quiero q el bloque O.id = 4 no rote
    if(state == GameState::Playing){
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

    if(!BlockFits()){
        state = GameState::GameOver;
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

}