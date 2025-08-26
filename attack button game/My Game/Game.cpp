/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "SpriteRenderer.h"
#include "ComponentIncludes.h"
#include "ParticleEngine.h"

#include "shellapi.h"

/// Delete the particle engine and the object manager. The renderer needs to
/// be deleted before this destructor runs so it will be done elsewhere.

CGame::~CGame(){
  delete m_pParticleEngine;
  delete m_pObjectManager;
} //destructor

/// Create the renderer, the object manager, and the particle engine, load
/// images and sounds, and begin the game.

void CGame::Initialize(){
  m_pRenderer = new LSpriteRenderer(eSpriteMode::Batched2D); 
  m_pRenderer->Initialize(eSprite::Size); 
  LoadImages(); //load images from xml file list

  m_pObjectManager = new CObjectManager; //set up the object manager 
  LoadSounds(); //load the sounds for this game

  m_pParticleEngine = new LParticleEngine2D(m_pRenderer);

  BeginGame();
} //Initialize

/// Load the specific images needed for this game. This is where `eSprite`
/// values from `GameDefines.h` get tied to the names of sprite tags in
/// `gamesettings.xml`. Those sprite tags contain the name of the corresponding
/// image file. If the image tag or the image file are missing, then the game
/// should abort from deeper in the Engine code leaving you with an error
/// message in a dialog box.

void CGame::LoadImages(){  
  m_pRenderer->BeginResourceUpload();

  m_pRenderer->Load(eSprite::Background, "floor"); 
  m_pRenderer->Load(eSprite::Player,  "player");
  m_pRenderer->Load(eSprite::Bullet,  "bullet");
  m_pRenderer->Load(eSprite::Bullet2, "bullet2");
  m_pRenderer->Load(eSprite::Smoke,   "smoke");
  m_pRenderer->Load(eSprite::Spark,   "spark");
  m_pRenderer->Load(eSprite::Turret,  "turret");
  m_pRenderer->Load(eSprite::Aqua, "aqua");
  m_pRenderer->Load(eSprite::Ball, "ball");
  m_pRenderer->Load(eSprite::Green, "green");
  m_pRenderer->Load(eSprite::Rucks, "rucks");
  m_pRenderer->Load(eSprite::TextBox, "textBox");
  m_pRenderer->Load(eSprite::BadEnd, "badEnd");
  m_pRenderer->Load(eSprite::BallIntro, "ballIntro");
  m_pRenderer->Load(eSprite::BallKill, "ballKill");
  m_pRenderer->Load(eSprite::BD1, "bd1");
  m_pRenderer->Load(eSprite::BDcommand1, "bdcommand1");
  m_pRenderer->Load(eSprite::BDtalk1, "bdtalk1");
  m_pRenderer->Load(eSprite::BDtalk2, "bdtalk2");
  m_pRenderer->Load(eSprite::BDtalk3, "bdtalk3");
  m_pRenderer->Load(eSprite::Death, "death");
  m_pRenderer->Load(eSprite::GD1, "gd1");
  m_pRenderer->Load(eSprite::GDcommand1, "gdcommand1");
  m_pRenderer->Load(eSprite::GDintro, "gdintro");
  m_pRenderer->Load(eSprite::GDkill, "gdkill");
  m_pRenderer->Load(eSprite::GDtalk1, "gdtalk1");
  m_pRenderer->Load(eSprite::GoodEnd, "goodEnd");
  m_pRenderer->Load(eSprite::Intro, "intro");
  m_pRenderer->Load(eSprite::RD1, "rd1");
  m_pRenderer->Load(eSprite::RDcommand1, "rdcommand1");
  m_pRenderer->Load(eSprite::RDcommand2, "rdcommand2");
  m_pRenderer->Load(eSprite::RDkill, "rdkill");
  m_pRenderer->Load(eSprite::RDtalk1, "rdtalk1");
  m_pRenderer->Load(eSprite::RDtalk2, "rdtalk2");
  m_pRenderer->Load(eSprite::RDtalk3, "rdtalk3");
  m_pRenderer->Load(eSprite::RDtalk4, "rdtalk4");
  m_pRenderer->Load(eSprite::RucksIntro, "rucksIntro");
  m_pRenderer->Load(eSprite::Arrow, "arrow");
  m_pRenderer->EndResourceUpload();
} //LoadImages

/// Initialize the audio player and load game sounds.

void CGame::LoadSounds(){
  m_pAudio->Initialize(eSound::Size);

  m_pAudio->Load(eSound::Grunt, "grunt");
  m_pAudio->Load(eSound::Clang, "clang");
  m_pAudio->Load(eSound::Gun, "gun");
  m_pAudio->Load(eSound::Ricochet, "ricochet");
  m_pAudio->Load(eSound::Start, "start");
} //LoadSounds

/// Release all of the DirectX12 objects by deleting the renderer.

void CGame::Release(){
  delete m_pRenderer;
  m_pRenderer = nullptr; //for safety
} //Release

/// Ask the object manager to create a player object and a turret object.

void CGame::CreateObjects(){
  m_pRenderer->GetSize(eSprite::Background, m_vWorldSize.x, m_vWorldSize.y); //init m_vWorldSize

  //m_pPlayer = (CPlayer*)m_pObjectManager->create(eSprite::Player, Vector2(64.0f, 64.0f));
  //m_pObjectManager->create(eSprite::Turret, Vector2(430.0f, 430.0f));
  //m_pObjectManager->create(eSprite::Ball, Vector2(510.0f, 370.0f));
  //m_pObjectManager->create(eSprite::Green, Vector2(520.0f, 370.0f));
  //m_pObjectManager->create(eSprite::Rucks, Vector2(520.0f, 370.0f));
  
  m_pTextBox = (CTextBox*)m_pObjectManager->create(eSprite::TextBox, Vector2(515.0f, 170.0f));
  m_pArrow = (CArrow*)m_pObjectManager->create(eSprite::Arrow, Vector2(140.0f, 230.0f));
  //m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BallKill, Vector2(515.0f, 170.0f));
  //m_pArrow = (CArrow*)m_pObjectManager->create(eSprite::Arrow, Vector2(140.0f, 70.0f));
  //m_pArrow = (CArrow*)m_pObjectManager->create(eSprite::Arrow, Vector2(560.0f, 230.0f));
  //m_pArrow = (CArrow*)m_pObjectManager->create(eSprite::Arrow, Vector2(600.0f, 70.0f));
} //CreateObjects

/// Call this function to start a new game. This should be re-entrant so that
/// you can restart a new game without having to shut down and restart the
/// program. Clear the particle engine to get rid of any existing particles,
/// delete any old objects out of the object manager and create some new ones.

void CGame::BeginGame(){  
  m_pParticleEngine->clear(); //clear old particles
  m_pObjectManager->clear(); //clear old objects

  talk = 0;
  command = 0;
  kill = false;
  check = false;
  swi = false;
  fren = false;
  intro = 0;

  /*if (m_nTalker == 0) {
      swi = true;
      while (swi == true) {
          m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::Intro, Vector2(515.0f, 170.0f));
      }
  }*/

  switch (m_nTalker) {
  case 0: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::Intro, Vector2(510.0f, 530.0f)); break;
  case 3: m_pObjectManager->create(eSprite::Ball, Vector2(510.0f, 420.0f)); break;
  case 2: m_pObjectManager->create(eSprite::Green, Vector2(520.0f, 420.0f)); break;
  case 1: m_pObjectManager->create(eSprite::Rucks, Vector2(520.0f, 420.0f)); break;
  case 4: {
      if (!RKill) {
          m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GoodEnd, Vector2(510.0f, 530.0f));
      }
      else {
          m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BadEnd, Vector2(510.0f, 530.0f));
      }
      break; }
  }
  CreateObjects(); //create new objects 
  m_eGameState = eGameState::Talking;
} //BeginGame

/// Poll the keyboard state and respond to the key presses that happened since
/// the last frame.

void CGame::KeyboardHandler(){
  m_pKeyboard->GetState(); //get current keyboard state 
  
  if (!dead) {
      if (intro < 1) {
          switch (m_nTalker) {
          case 0: break;
          case 3: {
              m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BallIntro, Vector2(515.0f, 170.0f)); swi = true;
              intro++;
              break; }
          case 2: {
              m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GDintro, Vector2(515.0f, 170.0f)); swi = true;
              intro++;
              break; }
          case 1: {
              m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RucksIntro, Vector2(515.0f, 170.0f)); swi = true;
              intro++;
              break; }
          }

      }


      if (m_pKeyboard->TriggerDown(VK_F1)) //help
          ShellExecute(0, 0, "https://larc.unt.edu/code/topdown/", 0, 0, SW_SHOW);

      if (m_pKeyboard->TriggerDown(VK_F2)) //toggle frame rate
          m_bDrawFrameRate = !m_bDrawFrameRate;

      if (m_pKeyboard->TriggerDown(VK_BACK)) //start game
          BeginGame();

      /*if(m_pPlayer){ //safety
        if(m_pKeyboard->TriggerDown(VK_UP)) //move forwards
          m_pPlayer->SetSpeed(100.0f);

        if(m_pKeyboard->TriggerUp(VK_UP)) //stop
          m_pPlayer->SetSpeed(0.0f);

        if(m_pKeyboard->TriggerDown(VK_RIGHT)) //rotate clockwise
          m_pPlayer->SetRotSpeed(-1.0f);

        if(m_pKeyboard->TriggerUp(VK_RIGHT)) //stop rotating clockwise
          m_pPlayer->SetRotSpeed(0.0f);

        if(m_pKeyboard->TriggerDown(VK_LEFT)) //rotate counterclockwise
          m_pPlayer->SetRotSpeed(1.0f);

        if(m_pKeyboard->TriggerUp(VK_LEFT)) //stop rotating counterclockwise
          m_pPlayer->SetRotSpeed(0.0f);

        if(m_pKeyboard->TriggerDown(VK_SPACE)) //fire gun
          m_pObjectManager->FireGun(m_pPlayer, eSprite::Bullet);

        if(m_pKeyboard->Down('D')) //strafe right
          m_pPlayer->StrafeRight();

        if(m_pKeyboard->Down('A')) //strafe left
          m_pPlayer->StrafeLeft();

        if(m_pKeyboard->Down(VK_DOWN)) //strafe back
          m_pPlayer->StrafeBack();
      } //if*/

      if (m_pKeyboard->TriggerDown(VK_UP)) {
          m_pTextBox->ScrollUp();
          m_pArrow->ScrollUp();
      }

      if (m_pKeyboard->TriggerDown(VK_DOWN)) {
          m_pTextBox->ScrollDown();
          m_pArrow->ScrollDown();
      }

      if (m_pKeyboard->TriggerDown(VK_LEFT)) {
          m_pTextBox->ScrollLeft();
          m_pArrow->ScrollLeft();
      }

      if (m_pKeyboard->TriggerDown(VK_RIGHT)) {
          m_pTextBox->ScrollRight();
          m_pArrow->ScrollRight();
      }

      if (m_pKeyboard->TriggerDown(VK_SPACE)) {
          if (m_nTalker == 0) {
              fren = true;
              m_pAudio->play(eSound::Clang);
          }
          else if (swi == false) {
              m_pTextBox->Select();
              if (m_pTextBox->Gettalk() > talk) { // if the player has chosen to talk
                  talk = m_pTextBox->Gettalk();
                  switch (m_nTalker) {
                  case 0: {
                      fren = true;
                  }
                  case 3: { // this is if the player is talking to the ball
                      switch (talk) {
                      case 1: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BDtalk1, Vector2(515.0f, 170.0f)); swi = true; break;
                      case 2: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BDtalk2, Vector2(515.0f, 170.0f)); swi = true; break;
                      case 3: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BDtalk3, Vector2(515.0f, 170.0f)); swi = true; fren = true; m_pAudio->play(eSound::Start); break;
                      }
                  } break;
                  case 2: { // this is if the player is talking to green
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GDtalk1, Vector2(515.0f, 170.0f)); swi = true;
                  } break;
                  case 1: { // this is if the player is talking to Rucks
                      switch (talk) {
                      case 1: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDtalk1, Vector2(515.0f, 170.0f)); swi = true; break;
                      case 2: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDtalk2, Vector2(515.0f, 170.0f)); swi = true; break;
                      case 3: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDtalk3, Vector2(515.0f, 170.0f)); swi = true; break;
                      case 4: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDtalk4, Vector2(515.0f, 170.0f)); swi = true; fren = true; m_pAudio->play(eSound::Start); break;
                      }
                  } break;
                  }//switch (m_nTalker)
              }//if
              if (m_pTextBox->Getcommand() > command) { // if the player has chosen to command
                  command = m_pTextBox->Getcommand();
                  switch (m_nTalker) {
                  case 0: {
                      fren = true;
                  }
                  case 3: { // this is if the player is commanding the ball
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BDcommand1, Vector2(515.0f, 170.0f));
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::Death, Vector2(510.0f, 530.0f));
                      dead = true;
                  } break;
                  case 2: { // this is if the player is commanding green
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GDcommand1, Vector2(515.0f, 170.0f));  swi = true; fren = true; m_pAudio->play(eSound::Start);
                  } break;
                  case 1: { // this is if the player is commanding Rucks
                      //switch (command) {
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDcommand1, Vector2(515.0f, 170.0f)); swi = true; break;
                      //case 2: m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDcommand2, Vector2(515.0f, 170.0f)); swi = true; fren = true; m_pAudio->play(eSound::Start); break;
                      //}
                  } break;
                  }//switch (m_nTalker)
              }//if
              if (m_pTextBox->Getkill() != kill) { // if the player has chosen to kill
                  kill = m_pTextBox->Getkill();
                  switch (m_nTalker) {
                  case 0: {
                      fren = true;
                  }
                  case 3: { // this is if the player is killing the ball
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BallKill, Vector2(515.0f, 170.0f));
                      RKill = true;
                  } break;
                  case 2: { // this is if the player is killing green
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GDkill, Vector2(515.0f, 170.0f));
                  } break;
                  case 1: { // this is if the player is killing Rucks
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RDkill, Vector2(515.0f, 170.0f));
                      //RKill = true;
                  } break;
                  }//switch (m_nTalker)
              }//if
              if (m_pTextBox->Getcheck() != check) {// if the player has chosen to check
                  switch (m_nTalker) {
                  case 0: {
                      fren = true;
                  }
                  case 1: { // this is if the player is killing the ball
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BallIntro, Vector2(515.0f, 170.0f));
                      swi = true;
                      check = false;
                      m_pTextBox->Setcheck();

                  } break;
                  case 2: { // this is if the player is killing green
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GDintro, Vector2(515.0f, 170.0f));
                      swi = true;
                      check = false;
                      m_pTextBox->Setcheck();
                  } break;
                  case 3: { // this is if the player is killing Rucks
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RucksIntro, Vector2(515.0f, 170.0f));
                      swi = true;
                      check = false;
                      m_pTextBox->Setcheck();
                  } break;
                  }//switch (m_nTalker)
              }//if
          }
          else {
              m_pBall->Close();
              swi = false;
              if (intro == 1) {
                  //m_pBall->Close();
                  switch (m_nTalker) {
                  case 0: break;
                  case 3: {
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::BD1, Vector2(515.0f, 170.0f)); swi = true;
                      intro++;
                      break; }
                  case 2: {
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::GD1, Vector2(515.0f, 170.0f)); swi = true;
                      intro++;
                      break; }
                  case 1: {
                      m_pBall = (CBallDialogueBox*)m_pObjectManager->create(eSprite::RD1, Vector2(515.0f, 170.0f)); swi = true;
                      intro++;
                      break; }
                  }

              }
          }
      }
  }
} //KeyboardHandler

/// Poll the XBox controller state and respond to the controls there.

void CGame::ControllerHandler(){
  if(!m_pController->IsConnected())return;

  m_pController->GetState(); //get state of controller's controls 
  
  if(m_pPlayer){ //safety
    m_pPlayer->SetSpeed(100*m_pController->GetRTrigger());
    m_pPlayer->SetRotSpeed(-2.0f*m_pController->GetRThumb().x);

    if(m_pController->GetButtonRSToggle()) //fire gun
      m_pObjectManager->FireGun(m_pPlayer, eSprite::Bullet);

    if(m_pController->GetDPadRight()) //strafe right
      m_pPlayer->StrafeRight();
  
    if(m_pController->GetDPadLeft()) //strafe left
      m_pPlayer->StrafeLeft();

    if(m_pController->GetDPadDown()) //strafe back
      m_pPlayer->StrafeBack();
  } //if
} //ControllerHandler

/// Draw the current frame rate to a hard-coded position in the window.
/// The frame rate will be drawn in a hard-coded position using the font
/// specified in `gamesettings.xml`.

void CGame::DrawFrameRateText(){
  const std::string s = std::to_string(m_pTimer->GetFPS()) + " fps"; //frame rate
  const Vector2 pos(m_nWinWidth - 128.0f, 30.0f); //hard-coded position
  //m_pRenderer->DrawScreenText(s.c_str(), pos); //draw to screen
} //DrawFrameRateText

/// Ask the object manager to draw the game objects. The renderer is notified of
/// the start and end of the frame so that it can let Direct3D do its
/// pipelining jiggery-pokery.

void CGame::RenderFrame(){
  m_pRenderer->BeginFrame(); //required before rendering

  m_pRenderer->Draw(eSprite::Background, m_vWorldSize/2.0f);  //draw background
  m_pObjectManager->draw(); //draw objects
  m_pParticleEngine->Draw(); //draw particles
  if(m_bDrawFrameRate)DrawFrameRateText(); //draw frame rate, if required

  m_pRenderer->EndFrame(); //required after rendering
} //RenderFrame

/// Make the camera follow the player, but don't let it get too close to the
/// edge unless the world is smaller than the window, in which case we just
/// center everything.

void CGame::FollowCamera(){
  if(m_pPlayer == nullptr)return; //safety
  Vector3 vCameraPos(m_pPlayer->GetPos()); //player position

  if(m_vWorldSize.x > m_nWinWidth){ //world wider than screen
    vCameraPos.x = std::max(vCameraPos.x, m_nWinWidth/2.0f); //stay away from the left edge
    vCameraPos.x = std::min(vCameraPos.x, m_vWorldSize.x - m_nWinWidth/2.0f);  //stay away from the right edge
  } //if
  else vCameraPos.x = m_vWorldSize.x/2.0f; //center horizontally.
  
  if(m_vWorldSize.y > m_nWinHeight){ //world higher than screen
    vCameraPos.y = std::max(vCameraPos.y, m_nWinHeight/2.0f);  //stay away from the bottom edge
    vCameraPos.y = std::min(vCameraPos.y, m_vWorldSize.y - m_nWinHeight/2.0f); //stay away from the top edge
  } //if
  else vCameraPos.y = m_vWorldSize.y/2.0f; //center vertically

  m_pRenderer->SetCameraPos(vCameraPos); //camera to player
} //FollowCamera

/// This function will be called regularly to process and render a frame
/// of animation, which involves the following. Handle keyboard input.
/// Notify the audio player at the start of each frame so that it can prevent
/// multiple copies of a sound from starting on the same frame.  
/// Move the game objects. Render a frame of animation.

void CGame::ProcessFrame(){
  KeyboardHandler(); //handle keyboard input
  ControllerHandler(); //handle controller input
  m_pAudio->BeginFrame(); //notify audio player that frame has begun
  
  m_pTimer->Tick([&](){ //all time-dependent function calls should go here
    m_pObjectManager->move(); //move all objects
    FollowCamera(); //make camera follow player
    m_pParticleEngine->step(); //advance particle animation
  });

  RenderFrame(); //render a frame of animation
  ProcessGameState(); //check for end of game
} //ProcessFrame

void CGame::ProcessGameState() {
    static float t = 0; //time at start of game

    //if (numSwitch == 1)
        //m_pAudio->play(eSound::Clang);

    switch (m_eGameState) {
        case eGameState::Talking: {
            if (m_pTextBox->kill || fren) {
                m_eGameState = eGameState::Waiting;
                t = m_pTimer->GetTime(); //start wait timer
            }
            
        }
        break;

        case eGameState::Waiting: {
            //m_pAudio->play(eSound::Clang);
            if (m_pTimer->GetTime() - t > 3) {
                m_nTalker++;
                BeginGame();
            }

            /*if (m_pObjectManager->GetDoorEnter())
                m_nNextLevel = (m_nNextLevel + 1); //advance next level
            BeginGame(); //restart game*/
        } //if
        break;
    } //switch
} //CheckForEndOfGame