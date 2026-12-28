#include "Modules/ModuleManager.h"

#if WITH_EDITOR && PLATFORM_MAC
#include "IUATHelperModule.h"
#include "Settings/EditorLoadingSavingSettings.h"
#include "HAL/FileManager.h"
#include "Misc/App.h"
#include "Misc/CoreDelegates.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

// Like PlayBern, only an empty local request directory enables this editor action.
// Stage a Development build without copying the app into a second archive.
class FSeekerlandEditorModule final : public FDefaultGameModuleImpl
{
    FDelegateHandle StartupHandle;
    static void PackageBern()
    {
        if (!GIsEditor || IsRunningCommandlet() || FApp::IsUnattended()) return;
        // Code-only is an explicit local request after a successful full cook of the same content.
        const FString Saved = FPaths::ProjectSavedDir();
        const FString Fast = Saved / TEXT("PackageBern-Atrium-CodeOnly");
        const bool CodeOnly = FPaths::DirectoryExists(Fast) && !FPaths::FileExists(Fast / TEXT("Build.txt"));
        const FString Request = CodeOnly ? Fast : Saved / TEXT("PackageBern-Atrium");
        if (CodeOnly)
        {
            FString Status;
            if (!FFileHelper::LoadFileToString(Status, *(Saved / TEXT("PackageBern-Atrium/Build.txt"))) ||
                !Status.StartsWith(TEXT("Completed")) ||
                !FPaths::FileExists(Saved / TEXT("Cooked/Mac/ue.projectstore")) ||
                !FPaths::FileExists(Saved / TEXT("Cooked/Mac/Seekerland/Metadata/DevelopmentAssetRegistry.bin"))) return;
        }
        if (!FPaths::DirectoryExists(Request)) return;
        TArray<FString> Entries;
        IFileManager::Get().FindFiles(Entries, *(Request / TEXT("*")), true, true);
        for (const auto& Entry : Entries) if (Entry != TEXT(".DS_Store")) return;
        const FString Project = FPaths::ConvertRelativePathToFull(FPaths::GetProjectFilePath());
        const FString Archive = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Saved/StagedBuilds"));
        if (FPaths::GetCleanFilename(Project) != TEXT("Seekerland.uproject") ||
            !FPaths::FileExists(FPaths::ProjectContentDir() / TEXT("Seekerland/Generated/Bern.umap")) ||
            !FPaths::FileExists(FPaths::ProjectContentDir() / TEXT("Geo/Bern/preview.bin"))) return;
        const FString Receipt = Request / TEXT("Build.txt");
        if (!FFileHelper::SaveStringToFile(TEXT("Requested Bern Development stage"), *Receipt,
            FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM, &IFileManager::Get(), FILEWRITE_NoReplaceExisting)) return;
        FString Args = FString::Printf(TEXT("-ScriptsForProject=\"%s\" BuildCookRun -project=\"%s\" "
            "-target=Seekerland -platform=Mac -clientconfig=Development -map=/Game/Seekerland/Generated/Bern "
            "-installed -nop4 -utf8output -build -cook -stage -pak -package"),
            *Project, *Project);
        if (CodeOnly) Args.ReplaceInline(TEXT(" -cook "), TEXT(" -skipcook "));
        UE_LOG(LogTemp, Display, TEXT("SL_BERN_PACKAGE_REQUESTED codeOnly=%d"), int32(CodeOnly));
        IUATHelperModule::Get().CreateUatTask(Args, FText::FromString(TEXT("Mac")),
            FText::FromString(TEXT("Bern verpacken")), FText::FromString(TEXT("Packaging")), nullptr, nullptr,
            [Receipt](FString Result, double Seconds)
            {
                const FString Status = FString::Printf(TEXT("%s (%.1f s)"), *Result, Seconds);
                FFileHelper::SaveStringToFile(Status, *Receipt);
                UE_LOG(LogTemp, Display, TEXT("SL_BERN_PACKAGE %s"), *Status);
            }, Archive);
    }
public:
    void StartupModule() override
    {
        // The runtime survey pairs region.png with region.bin. Treat neither as an
        // import request. Otherwise the MetaHuman .bin importer collides with the PNG.
        if(GIsEditor && !IsRunningCommandlet())
        {
            auto* Import=GetMutableDefault<UEditorLoadingSavingSettings>();
            for(auto& Folder:Import->AutoReimportDirectorySettings)
            {
                if(Folder.SourceDirectory!=TEXT("/Game/") && Folder.SourceDirectory!=TEXT("/Game")) continue;
                if(!Folder.Wildcards.ContainsByPredicate([](const FAutoReimportWildcard& Rule)
                    {return !Rule.bInclude && Rule.Wildcard==TEXT("Geo/Bern/*");}))
                {
                    auto& Exclusion=Folder.Wildcards.AddDefaulted_GetRef();
                    Exclusion.Wildcard=TEXT("Geo/Bern/*");
                    Exclusion.bInclude=false;
                }
                UE_LOG(LogTemp,Display,TEXT("SL_GEO runtime directory excluded from automatic import"));
            }
        }
        StartupHandle = FCoreDelegates::OnFEngineLoopInitComplete.AddStatic(&PackageBern);
    }
    void ShutdownModule() override
    {
        FCoreDelegates::OnFEngineLoopInitComplete.Remove(StartupHandle);
    }
};
IMPLEMENT_PRIMARY_GAME_MODULE(FSeekerlandEditorModule, Seekerland, "Seekerland");
#else
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Seekerland, "Seekerland");
#endif
