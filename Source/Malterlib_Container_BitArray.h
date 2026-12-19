// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer
{
	template <umint t_nBits>
	struct TCBitArray
	{
	private:
		template <bool t_bIsSmaller, typename t_CDummy = void>
		struct TCSizeHelper
		{
			using CType = uaint;
		};

		template <typename t_CDummy>
		struct TCSizeHelper<true, t_CDummy>
		{
			using CType = NTraits::TCUnsigned<NTraits::TCIntFromSizeLarger<(t_nBits + 7) / 8, true>>;
		};

	public: // NOLINT(malterlib-member-order): the public CEntryType uses TCSizeHelper
		using CEntryType = typename TCSizeHelper<(t_nBits < sizeof(uaint) * 8)>::CType;

		constexpr TCBitArray(bool _bInitValues = true);

		void f_Clear();

		template <typename tf_CStream>
		void f_Feed(tf_CStream &_Stream) const;
		template <typename tf_CStream>
		void f_Consume(tf_CStream &_Stream);

		void f_SetBit(umint _Bit, bool _bValue);
		template <bool tf_bValue>
		void f_SetBit(umint _Bit);

		template <bool tf_bValue>
		void f_SetBitRange(umint _StartBit, umint _nBits);
		void f_SetBitRange(umint _StartBit, umint _nBits, bool _bValue);

		template <bool tf_bValue>
		bool f_SetBitRangeWholeEntrySet(umint _StartBit, umint _nBits);

		template <bool tf_bValue>
		bool f_SetBitWholeEntrySet(umint _Bit);
		bool f_SetBitWholeEntrySet(umint _Bit, bool _bValue);

		bool f_GetBit(umint _Bit) const;
		bool f_GetWholeEntrySet(umint _Bit) const;

		aint f_FindFreeBit() const;
		aint f_FindFreeBit(umint _StartBitApproximately) const;
		aint f_FindFreeBitAndSet(umint _StartBitApproximately);

		aint f_FindFreeBitReverse() const;
		aint f_FindFreeBitReverse(umint _StartBitApproximately) const;
		aint f_FindFreeBitReverseAndSet(umint _StartBitApproximately);

		bool f_IsFullySet() const;
		bool f_IsFullyFree() const;

		template <typename tf_CFunctor>
		void f_EnumFreeBits(DMibRunsGivenFunctionInPlace tf_CFunctor &&_Functor, umint _StartBit = 0, umint _EndBit = t_nBits) const;
		template <typename tf_CFunctor>
		void f_EnumFreeBitRanges(DMibRunsGivenFunctionInPlace tf_CFunctor &&_Functor, umint _StartBit = 0, umint _EndBit = t_nBits) const;

		template <typename tf_CFunctor>
		void f_EnumSetBits(DMibRunsGivenFunctionInPlace tf_CFunctor &&_Functor, umint _StartBit = 0, umint _EndBit = t_nBits) const;
		template <typename tf_CFunctor>
		void f_EnumSetBitRanges(DMibRunsGivenFunctionInPlace tf_CFunctor &&_Functor, umint _StartBit = 0, umint _EndBit = t_nBits) const;

		aint f_FindFreeBitAndSet();
		aint f_FindFreeBitReverseAndSet();
		aint f_FindUpperBound(umint _StartBit) const;

	private:
		aint fp_FindFreeBit(umint &_iEntry) const;
		aint fp_FindFreeBit(umint _StartBitApproximately, umint &_iEntry) const;

		aint fp_FindFreeBitReverse(umint &_iEntry) const;
		aint fp_FindFreeBitReverse(umint _StartBitApproximately, umint &_iEntry) const;

		template <bool tf_bValue>
		CEntryType fp_SetBit(CEntryType _Entry, umint _Bit);
		CEntryType fp_SetBit(CEntryType _Entry, umint _Bit, bool _bValue);
		template <bool tf_bValue>
		CEntryType fp_SetBitRange(CEntryType _Entry, umint _Bit, umint _nBits);

		static constexpr aint mcp_NumBitsPerEntry = sizeof(CEntryType) * 8;
		static constexpr aint mcp_NumEntries = (t_nBits + mcp_NumBitsPerEntry - 1) / mcp_NumBitsPerEntry;
		static constexpr CEntryType mcp_FullySet = TCLimitsInt<CEntryType>::mc_Max;
		static constexpr CEntryType mcp_FullySetLast = ((CEntryType(1) << (t_nBits - (t_nBits / (mcp_NumBitsPerEntry)) * (mcp_NumBitsPerEntry))) - 1);
		static constexpr CEntryType mcp_FullyUnset = 0;

		CEntryType mp_Entries[mcp_NumEntries];
	};
}

#include "Malterlib_Container_BitArray.hpp"

#ifndef DMibPNoShortCuts
using namespace NMib::NContainer;
#endif
