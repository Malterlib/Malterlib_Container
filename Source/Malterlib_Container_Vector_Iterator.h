// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	template <typename t_CIteratorData>
	struct DMibEntryIterator TCVectorIterator
	{
		TCVectorIterator();
		TCVectorIterator(DMibKeepsArgument t_CIteratorData *_pBegin, DMibKeepsArgument t_CIteratorData *_pEnd);
		TCVectorIterator(DMibKeepsArgument TCVectorIterator const &_iToCopy);

		inline_small TCVectorIterator &operator = (DMibKeepsArgument TCVectorIterator const &_iToCopy);
		inline_small bool operator == (TCVectorIterator const &_iOther) const noexcept;
		DMibReturnsReachable() inline_small operator t_CIteratorData * () const;
		DMibReturnsReachable() inline_small t_CIteratorData *operator -> () const;
		DMibKeepsEntries inline_small TCVectorIterator &operator ++ ();
		DMibKeepsEntries inline_small TCVectorIterator &operator += (smint _Offset);

		inline_small umint f_GetLen() const;
		DMibGivesEntry inline_small TCVectorIterator f_GetIterator() const;

	private:
		inline_small t_CIteratorData *fp_GetCurrent() const;

		t_CIteratorData *mp_pBegin;
		t_CIteratorData *mp_pEnd;
	};
};
