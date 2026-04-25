#include "BasicEventFlag.h"
#include "InteractActions.h"

void UBasicEventFlag::CompleteFlag(AActor* Target, ABaseForCharacters* Interactor)
{
	EventHasHappened = true;
	for (UInteractActions* Action : Actions)
	{
		if (Action)
		{
			Action->ExecuteAction(Target, Interactor);
		}
	}
}
