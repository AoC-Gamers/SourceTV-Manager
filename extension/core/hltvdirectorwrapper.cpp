#include "core/hltvdirectorwrapper.h"
#include "extension.h"

HLTVDirectorWrapper g_HLTVDirectorWrapper;

void HLTVDirectorWrapper::SetPVSEntity(int index)
{
	static int offset = -1;
	if (offset == -1 && !g_pGameConf->GetOffset("CHLTVDirector::m_iPVSEntity", &offset))
	{
		ReportGamedataFailure("Offsets", "CHLTVDirector::m_iPVSEntity", "server", "layout binding is missing");
		return;
	}

	*(int *)((intptr_t)hltvdirector + offset) = index;
}

void HLTVDirectorWrapper::SetPVSOrigin(Vector pos)
{
	static int offset = -1;
	if (offset == -1 && !g_pGameConf->GetOffset("CHLTVDirector::m_vPVSOrigin", &offset))
	{
		ReportGamedataFailure("Offsets", "CHLTVDirector::m_vPVSOrigin", "server", "layout binding is missing");
		return;
	}

	Vector *m_vPVSOrigin = (Vector *)((intptr_t)hltvdirector + offset);
	*m_vPVSOrigin = pos;
}

void HLTVDirectorWrapper::SetNextThinkTick(int tick)
{
	static int offset = -1;
	if (offset == -1 && !g_pGameConf->GetOffset("CHLTVDirector::m_nNextShotTick", &offset))
	{
		ReportGamedataFailure("Offsets", "CHLTVDirector::m_nNextShotTick", "server", "layout binding is missing");
		return;
	}

	*(int *)((intptr_t)hltvdirector + offset) = tick;
}
