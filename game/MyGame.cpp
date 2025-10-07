#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void) : 
	m_back(CVector(275, 100), "back.png", CColor::Blue(), 0),
	m_digit(CVector(400, 300), 95, 100, 1, CColor::White(), CColor::DarkGray(32), "0", "arial.ttf", 84, 0),
	m_value(0),
	m_base(10),
	m_nDigits(4)

{
	m_pButtonPressed = NULL;

	m_animState = ANIM_NONE;
	m_animStartTime = 0;
	m_animDuration = 500;

	m_toggleSign = false;

	m_keyInStartTime = 0;
	int m_nKeyInPos = 3;
}

CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
}

void CMyGame::OnDraw(CGraphics* g)
{
	static std::string DIGITS = "0123456789ABCDEF";

	Uint32 t = GetTime();
	for (int i = 0; i < m_nDigits; i++)
	{
		m_digit.Select(m_toggleSign && i == 0);

		int digit = (m_value / (int)pow(m_base, m_nDigits - i - 1)) % m_base;
		int prevDigit = (m_prevValue / (int)pow(m_base, m_nDigits - i - 1)) % m_base;
		float fAnim = (t - m_animStartTime) / (float)m_animDuration;
		if (fAnim > 1) m_animState = ANIM_NONE;
		if (digit == prevDigit) fAnim = 1; // no animation if digit did not change
		switch (m_animState)
		{
		case ANIM_UP:
			m_digit.SetText(std::string(1, DIGITS[prevDigit]), 84, "arial.ttf");
			m_digit.SetPosition(CVector(100 + i * 100, 100 + fAnim * 100));
			m_digit.Draw(g);

			m_digit.SetText(std::string(1, DIGITS[digit]), 84, "arial.ttf");
			m_digit.SetPosition(CVector(100 + i * 100, fAnim * 100));
			m_digit.Draw(g);

			break;
		
		case ANIM_DOWN:
			m_digit.SetText(std::string(1, DIGITS[prevDigit]), 84, "arial.ttf");
			m_digit.SetPosition(CVector(100 + i * 100, 100 - fAnim * 100));
			m_digit.Draw(g);

			m_digit.SetText(std::string(1, DIGITS[digit]), 84, "arial.ttf");
			m_digit.SetPosition(CVector(100 + i * 100, 200 - fAnim * 100));
			m_digit.Draw(g);
			break;

		case ANIM_NONE:
			m_digit.SetText(std::string(1, DIGITS[digit]), 84, "arial.ttf");
			m_digit.SetPosition(CVector(100 + i * 100, 100));
			m_digit.Draw(g);
		}
	}

	m_back.Draw(g);
	for (CSpriteButton *pButton : m_buttons)
		pButton->Draw(g);

}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	m_buttons.push_back(new CSpriteButton(CVector(495, 150), 40, 40, 2, CColor::White(), CColor::DarkGray(32), "+", "arial.ttf", 36, 0));
	m_buttons.push_back(new CSpriteButton(CVector(495, 110), 40, 40, 3, CColor::White(), CColor::DarkGray(32), "-", "arial.ttf", 36, 0));
	m_buttons.push_back(new CSpriteButton(CVector(495, 45), 40, 30, 4, CColor::White(), CColor::DarkGray(32), "DEC", "arial.ttf", 14, 0));
	for (CSpriteButton* pButton : m_buttons)
	{
		pButton->SetHoverTextColor(CColor::White());
	}

	m_digit.SetSelectedBackColor(CColor::DarkGray(192));
	m_digit.SetSelectedTextColor(CColor::DarkRed(192));
}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
}

// called when a new level started - first call for nLevel = 1
void CMyGame::OnStartLevel(Sint16 nLevel)
{
}

// called when the game is over
void CMyGame::OnGameOver()
{
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnDigit(int digit)
{
	if (digit >= m_base) return; // ignore invalid digit for current base
	Uint32 t = GetTime();
	if (t - m_keyInStartTime > 2000) // reset input if more than 2 seconds passed
		m_nKeyInPos = m_nDigits - 1;
	m_keyInStartTime = t;

	// set digit at current position
	int posValue = (int)pow(m_base, m_nKeyInPos);
	int curValue = (m_value / posValue) % m_base;
	m_value = m_value - curValue * posValue + digit * posValue;
	m_nKeyInPos--;
	if (m_nKeyInPos < 0) m_nKeyInPos = m_nDigits - 1;
}

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
		NewGame();

	if (sym == SDLK_UP || sym == SDLK_KP_PLUS) OnButton(m_buttons[0], CMD_PLUS);
	if (sym == SDLK_DOWN || sym == SDLK_KP_MINUS) OnButton(m_buttons[1], CMD_MINUS);

	if (sym >= SDLK_0 && sym <= SDLK_9) OnDigit(sym - SDLK_0);
	if (sym >= SDLK_a && sym <= SDLK_f) OnDigit(10 + sym - SDLK_a);

	if (sym == SDLK_s) m_toggleSign = !m_toggleSign;
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnButton(CSpriteButton *pButton, Uint16 nCmdId)
{
	switch (nCmdId)
	{
	case CMD_PLUS:
	{
		// increment value
		m_animStartTime = GetTime();
		m_prevValue = m_value;
		m_animState = ANIM_UP;
		m_value = m_value + 1;
		if (m_value >= (int)pow(m_base, m_nDigits)) m_value = 0;
		break;
	}
	case CMD_MINUS:
	{
		// increment value
		m_animStartTime = GetTime();
		m_prevValue = m_value;
		m_animState = ANIM_DOWN;
		m_value = m_value - 1;
		if (m_value < 0) m_value = (int)pow(m_base, m_nDigits) - 1;
		break;
	}
	case CMD_BASE: 
		switch (m_base)
		{
		case 10: m_base = 16; pButton->SetText("HEX", 14, "arial.ttf"); break;
		case 16: m_base = 2; pButton->SetText("BIN", 14, "arial.ttf"); break;
		case 2: m_base = 10; pButton->SetText("DEC", 14, "arial.ttf"); break;
		}
		m_value = m_value % (int)pow(m_base, m_nDigits); // adjust value to new base
		break;
	}

}

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	for (CSpriteButton* pButton : m_buttons)
		pButton->Hover(pButton->IsVisible() && pButton->IsEnabled() && pButton->HitTest(x, y));
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	m_pButtonPressed = NULL;
	for (CSpriteButton* pButton : m_buttons)
		if (pButton->IsVisible() && pButton->IsEnabled() && pButton->HitTest(x, y))
			m_pButtonPressed = pButton;
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
	if (m_pButtonPressed)
	{
		if (m_pButtonPressed->IsEnabled() && m_pButtonPressed->HitTest(x, y))
			OnButton(m_pButtonPressed, m_pButtonPressed->GetCmd());
		m_pButtonPressed = NULL;
	}
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
