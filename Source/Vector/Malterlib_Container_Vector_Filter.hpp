// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	template <typename t_CData, typename t_CAllocator, typename t_COptions>
	template <typename tf_CThis, typename tf_FPredicate>
	auto TCVector<t_CData, t_CAllocator, t_COptions>::f_Filter(this tf_CThis &&_This, DMibRunsGivenFunctionInPlace tf_FPredicate &&_fPredicate)
	{
		TCVector Ret;
		if (_This.f_IsEmpty())
			return Ret;

		umint iElement = 0;
		for (auto &Element : _This)
		{
			if (NPrivate::fg_InvokeVectorIteratorFunctor(_fPredicate, fg_ForwardAs<tf_CThis>(Element), iElement, fg_Forward<tf_CThis>(_This)))
				Ret.f_Insert(fg_ForwardAs<tf_CThis>(Element));
			++iElement;
		}

		return Ret;
	}
}
