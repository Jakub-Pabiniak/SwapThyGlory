#include "BasicEventFlag.h"
#include "InteractActions.h"
#include "MainGameGameInstance.h"
void UBasicEventFlag::CompleteFlag(AActor* Target, ABaseForCharacters* Interactor)
{
	UMainGameGameInstance* GameInstance = CastChecked<UMainGameGameInstance>(Target->GetGameInstance());
	GameInstance->CompletedEvents.Add(FlagID);
	for (UInteractActions* Action : Actions)
	{
		if (Action)
		{
			Action->ExecuteAction(Target, Interactor);
		}
	}
}
