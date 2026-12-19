// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator>
	auto TCMap<t_CKey, t_CValue, t_CCompare, t_CAllocator>::fs_NodeFromData(CUserData *_pData) -> CNodeDestructive *
		requires (!NTraits::cIsReference<t_CValue>)
	{
		umint Offset = CNode::fs_GetOffset();
		return (CNodeDestructive *)(((uint8 *)_pData) - Offset);
	}

	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator>
	auto TCMap<t_CKey, t_CValue, t_CCompare, t_CAllocator>::fs_NodeFromDataConst(CUserData const *_pData) -> CNode const *
		requires (!NTraits::cIsReference<t_CValue>)
	{
		umint Offset = CNode::fs_GetOffset();
		return (CNode const *)(((uint8 const *)_pData) - Offset);
	}

	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator>
	auto TCMap<t_CKey, t_CValue, t_CCompare, t_CAllocator>::fs_GetKey(CUserData const *_pData) -> t_CKey const &
		requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
	{
		CNode const *pNode = fs_NodeFromDataConst(_pData);
		return pNode->mp_Key;
	}

	template <typename t_CKey, typename t_CValue, typename t_CCompare, typename t_CAllocator>
	auto TCMap<t_CKey, t_CValue, t_CCompare, t_CAllocator>::fs_GetKey(CUserData const &_Data) -> t_CKey const &
		requires (!NTraits::cIsReference<t_CValue>) //This function is not supported when mapping reference types
	{
		CNode const *pNode = fs_NodeFromDataConst(&_Data);
		return pNode->mp_Key;
	}
}
