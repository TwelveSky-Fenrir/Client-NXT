#include "H01_Platform.h"

#include "CIMGUI.h"

MyCustom my;

// Data
//static LPDIRECT3D9              g_pD3D = NULL;
static LPDIRECT3DDEVICE9        g_pd3dDevice = NULL;
static D3DPRESENT_PARAMETERS    g_d3dpp = {};
static HWND                     g_Hwnd = NULL;

static BOOL mCreateNangin = FALSE;
#ifndef LNW33
#define USE_CREATE_NANGIN
static bool sCreateNangin = false;
int cimgui_GetTribe()
{
    if (!sCreateNangin)
        return mMYINFO->mCreateAvatar.aPreviousTribe;
    return 3;
}
#else
int cimgui_GetTribe()
{
    return mMYINFO->mCreateAvatar.aPreviousTribe;
}
#endif

void ImGUIStart()
{
    if (!mGXD->mGraphicDevice)
        return;

    my.mGuildPng.clear();
    g_pd3dDevice = mGXD->mGraphicDevice;
    g_Hwnd = mApp->hMainWindow;

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiContext& g = *ImGui::GetCurrentContext();
    g.SettingsLoaded = false;
    ImGuiIO& io = ImGui::GetIO(); (void)io;    
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsClassic();

    //ImGuiStyle& style = ImGui::GetStyle();
    //style.Colors[ImGuiCol_CheckMark] = ImVec4(0.184f, 0.407f, 0.193f, 1.00f);

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init( g_Hwnd );
    ImGui_ImplDX9_Init( g_pd3dDevice );
}

void ImGUIFree()
{
    if (!g_pd3dDevice)
        return;
    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

#ifdef USE_GUILD_LOGO
void FindGuildLogo( const char* tFolderNum )
{
    char tFolder[256];
    WIN32_FIND_DATA ffd;
    HANDLE hFind;
    //LARGE_INTEGER filesize;
    DWORD dwError;

    sprintf( tFolder, "G05_GMARK\\%s\\**", tFolderNum);
    hFind = FindFirstFile(tFolder, &ffd);

    my.mGuildPng.clear();
    if (INVALID_HANDLE_VALUE == hFind)
    {
        printf(TEXT("FindFirstFile : INVALID_HANDLE_VALUE"));
        return;
    }

    do
    {
        if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            //printf(TEXT("  %s   <DIR>\n"), ffd.cFileName);
        }
        else
        {
            //filesize.LowPart = ffd.nFileSizeLow;
            //filesize.HighPart = ffd.nFileSizeHigh;
            //printf(TEXT("  %s   %ld bytes\n"), ffd.cFileName, filesize.QuadPart);
            my.mGuildPng.push_back(ffd.cFileName);
        }
    } while (FindNextFile(hFind, &ffd) != 0);

    dwError = GetLastError();
    if (dwError != ERROR_NO_MORE_FILES)
    {
        printf(TEXT("FindFirstFile : ERROR_NO_MORE_FILES"));
    }
    FindClose(hFind);
}
#endif

void CIMGUI::Begin()
{
    // Start the Dear ImGui frame
    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    // Our state
//    static bool show_demo_window = true;
//    static bool show_another_window = false;
//    if (show_demo_window)
//        ImGui::ShowDemoWindow(&show_demo_window);
//    {
//        static float f = 0.0f;
//        static int counter = 0;
//    
//        if (ImGui::Begin("Hello, world!")) {
//
//            ImGui::Text("This is some useful text.");               // Display some text (you can use a format strings too)
//            ImGui::Checkbox("Demo Window", &show_demo_window);      // Edit bools storing our window open/close state
//            ImGui::Checkbox("Another Window", &show_another_window);
//            
//            if (ImGui::Button("Button"))                            // Buttons return true when clicked (most widgets return true when edited/activated)
//                counter++;
//            ImGui::SameLine();
//            ImGui::Text("counter = %d", counter);
//            
//            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
//
//            ImGui::End();
//        }
//    }
//    
//    // 3. Show another simple window.
//    if (show_another_window)
//    {
//        if (ImGui::Begin("Another Window", &show_another_window)) {
//            ImGui::Text("Hello from another window!");
//            if (ImGui::Button("Close Me"))
//                show_another_window = false;
//            ImGui::End();
//        }
//    }

#ifdef USE_CREATE_NANGIN
    if(mCreateNangin)
    {
        static ImGuiWindowFlags nangin_cr_flags = 0;
        //nangin_cr_flags |= ImGuiWindowFlags_NoTitleBar;
        //nangin_cr_flags |= ImGuiWindowFlags_NoScrollbar;
        //nangin_cr_flags |= ImGuiWindowFlags_MenuBar;
        //nangin_cr_flags |= ImGuiWindowFlags_NoMove;
        //nangin_cr_flags |= ImGuiWindowFlags_NoResize;
        //nangin_cr_flags |= ImGuiWindowFlags_NoCollapse;
        //nangin_cr_flags |= ImGuiWindowFlags_NoNav;
        nangin_cr_flags |= ImGuiWindowFlags_NoBackground;
        //nangin_cr_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
        //nangin_cr_flags |= ImGuiWindowFlags_UnsavedDocument;
        nangin_cr_flags |= ImGuiWindowFlags_NoSavedSettings;
        nangin_cr_flags |= ImGuiWindowFlags_NoDecoration;
        int sX = mMYINFO->mScreenXSize - 335;
        int sY = 73;
        float pX = float( sX + 196 + GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[42]) );
        float pY = float( sY + 78 - 10 );
        ImGui::SetNextWindowPos(ImVec2(pX, pY));
        //ImGui::SetNextWindowSize(ImVec2(200, 330));

        ImGui::Begin("CreateCharacter", 0, nangin_cr_flags);
        {
            if (ImGui::Checkbox("##CreateNangin", &sCreateNangin))
            {
            }
            mMYINFO->mCreateAvatar.aTribe = cimgui_GetTribe();
        }
        ImGui::End();
    }
#endif

#ifdef USE_GUILD_LOGO
    static ImGuiWindowFlags window_flags = 0;
    /*if (no_titlebar)      */  window_flags |= ImGuiWindowFlags_NoTitleBar;
    /*if (no_scrollbar)     */  window_flags |= ImGuiWindowFlags_NoScrollbar;
    /*if (!no_menu)         */  window_flags |= ImGuiWindowFlags_MenuBar;
    /*if (no_move)          */  window_flags |= ImGuiWindowFlags_NoMove;
    /*if (no_resize)        */  window_flags |= ImGuiWindowFlags_NoResize;
    /*if (no_collapse)      */  window_flags |= ImGuiWindowFlags_NoCollapse;
    /*if (no_nav)           */  window_flags |= ImGuiWindowFlags_NoNav;
    /*if (no_background)    */  //window_flags |= ImGuiWindowFlags_NoBackground;
    /*if (no_bring_to_front)*/  //window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
    /*if (unsaved_document) */  //window_flags |= ImGuiWindowFlags_UnsavedDocument;
    /*if (no_saved_settings) */ window_flags |= ImGuiWindowFlags_NoSavedSettings;
    //if (ImGui::TreeNode("Child windows"))

    if (my.mOpenGuildLogo)
    {
        float X = float(GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[761]) - 190);
        float Y = float(GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[761]));
        ImGui::SetNextWindowPos( ImVec2(X,Y) );
        ImGui::SetNextWindowSize( ImVec2( 200, 330 ) );
        if (ImGui::Begin("Guild Logo", 0, window_flags)) {

            //ImGui::Text("This is some useful text.");
            //ImGui::Text("                         ");
            ImGui::Text("Guild Logo");
            {
                ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 5.0f);
                ImGui::BeginChild("ChildR", ImVec2(0, 260), true);
                //if (ImGui::BeginMenuBar())
                //{
                //    if (ImGui::BeginMenu("Menu"))
                //    {
                //        ImGui::EndMenu();
                //    }
                //    ImGui::EndMenuBar();
                //}

                if( my.mChooseGuildLogo[1] == -1 && my.mChooseGuildLogo[0] == -1 )
                    ImGui::Text("Folder & File");
                if( my.mChooseGuildLogo[1] != -1 && my.mChooseGuildLogo[0] == -1 )
                    ImGui::Text( "G05_GMARK/%03d", my.mChooseGuildLogo[1] + 1 );
                else if( my.mChooseGuildLogo[1] != -1 && my.mChooseGuildLogo[0] != -1 )
                    ImGui::Text( "G05_GMARK/%03d/%03d.png", my.mChooseGuildLogo[1] + 1, my.mChooseGuildLogo[0] + 1 );

                {
                    // Using the _simplified_ one-liner Combo() api here
                    // See "Combo" section for examples of how to use the more flexible BeginCombo()/EndCombo() api.
                    
                    ImGui::Combo("", &my.mChooseGuildLogo[1], mGuildFolder, IM_ARRAYSIZE(mGuildFolder) );
                    if (my.mChooseGuildLogo[1] != -1 && my.mChooseGuildLogo[1] != my.mChooseGuildLogo[2])
                    {
                        my.mChooseGuildLogo[0] = -1;
                        my.mChooseGuildLogo[2] = my.mChooseGuildLogo[1];
                        FindGuildLogo(mGuildFolder[my.mChooseGuildLogo[1]]);
                    }
                }

                if (my.mChooseGuildLogo[1] != -1 && my.mGuildPng.size())
                {
                    if (ImGui::BeginTable("split", 2, 0))// ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings))
                    {
                        for (size_t i = 0; i < my.mGuildPng.size(); i++)
                        {
                            ImGui::TableNextColumn();
                            if (ImGui::Button( my.mGuildPng[i].c_str(), ImVec2(-FLT_MIN, 0.0f)) )
                            {
                                my.mChooseGuildLogo[0] = (int)i;
                            }
                        }
                        ImGui::EndTable();
                    }
                }

                ImGui::EndChild();
                ImGui::PopStyleVar();

                //ImGui::TreePop();

                //ImGui::End();
            }
            if ( my.mChooseGuildLogo[0] != -1 && my.mChooseGuildLogo[1] != -1 && my.mGuildPng.size())
            {
                if (ImGui::Button("         Apply         "))
                {
                    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                    {
                        BYTE a3[500];
                        int folder = atoi(mGuildFolder[my.mChooseGuildLogo[1]]);
                        int filePng = atoi(my.mGuildPng[my.mChooseGuildLogo[0]].c_str());
                        int res = ((folder % 100000) * 1000) + (filePng % 1000);
                        //ex res = 1300 .png
                        CopyMemory( &a3[0], &res, 4 );
                       mTRANSFER->T_GUILD_WORK_SEND(1001, a3);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                }
            }

            ImGui::End();
        }
    }
#endif
}

void CIMGUI::Render()
{
    ImGui::EndFrame();
    ImGui::Render();
    ImGui_ImplDX9_RenderDrawData( ImGui::GetDrawData() );
}

void CIMGUI::End()
{
    #ifndef LNW33
    mCreateNangin = mMAIN->mMainMode == 4 && mMAIN->mSubMode > 0 && mMAIN->mSelectType == 2;
    #endif

    if ( mCreateNangin || my.mOpenGuildLogo )
    {
        CIMGUI::Begin();
        CIMGUI::Render();
    }

}
