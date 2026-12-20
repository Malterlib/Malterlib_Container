// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once
#include <Mib/Core/Core>

namespace NMib::NContainer
{
	struct CPagedByteVector
	{
		enum EMatchResult
		{
			EMatchResult_None
			, EMatchResult_Partial
			, EMatchResult_Full
		};

		inline CPagedByteVector(umint _PageSize = 1024);
		~CPagedByteVector();

		CPagedByteVector(CPagedByteVector &&_Other) = delete;
		CPagedByteVector(CPagedByteVector const &_Other) = delete;
		CPagedByteVector &operator = (CPagedByteVector &&_Other) = delete;
		CPagedByteVector &operator = (CPagedByteVector const &_Other) = delete;

		inline bool f_IsEmpty() const;
		inline umint f_GetLen() const;

		inline umint f_GetPageSize() const;

		inline umint f_GetFirstPageSpace() const;

		void f_InsertFront(uint8 const *_pPtr, umint _nBytes);
		void f_InsertBack(uint8 const *_pPtr, umint _nBytes);

		void f_RemoveFront(umint _nBytes);
		void f_RemoveBack(umint _nBytes);

		// If _pMatch is found at the front it is removed and this returns true.
		// else this returns false and the data is untouched.
		bool f_ExpectAndRemoveFront(uint8 const *_pMatch, umint _nMatchBytes);

		// If _pMatch is found at the front it is removed and this returns EMatchResult_Full.
		// If the buffer ends before a whole _pMatch is found (but all existing buffer bytes match
		// _pMatch) then EMatchResult_Partial is returned and the buffer is untouched.
		// If the buffer cannot match _pMatch then EMatchResult_None is returned and the buffer
		// is untouched.
		EMatchResult f_ExpectAndRemoveFrontEx(uint8 const *_pMatch, umint _nMatchBytes);

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes)
		template <typename tf_FReader>
		inline bool f_Read(umint _iStart, umint _nBytes, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		// tf_FReader is of the format: void (umint _iStart, uint8  *_pPtr, umint _nBytes)
		template <typename tf_FReader>
		inline bool f_Mutate(umint _iStart, umint _nBytes, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes)
		template <typename tf_FReader>
		inline bool f_ReadFront(umint _nBytes, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes, umint _nTotalBytes)
		template <typename tf_FReader>
		inline bool f_ReadFront(DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes)
		template <typename tf_FReader>
		inline bool f_ReadBack(umint _nBytes, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		bool f_FindFront(uint8 const *_pMatch, umint _nMatchBytes, umint &o_iPos) const;

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes, umint _nTotalBytes)
		template <typename tf_FReader>
		inline bool f_ReadFrontUntil(uint8 const *_pMatch, umint _nMatchBytes, umint &o_iPos, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		// Searches from the front for _pMatch.
		// If a full match is found EMatchResult_Full is returned and o_iPos is set to the offset of
		// the start of _pMatch in the buffer.
		// If the buffer ends with a prefix of _pMatch EMatchResult_Partial is returned and o_iPos is set
		// to the offset of the start of the potential match.
		// 	NOTE: This doesn't mean that a match will definitely occur at this pos in the future!
		// 	just that it could.
		// If the buffer does not contain either a full match of _pMatch or end with a partial match
		// then EMatchResult_None is returned and o_iPos is unchanged.
		EMatchResult f_FindFrontEx(uint8 const *_pMatch, umint _nMatchBytes, umint &o_iPos) const;

		// tf_FReader is of the format: void (umint _iStart, uint8 const *_pPtr, umint _nBytes, umint _nTotalBytes)
		// Reads bytes (fed to _fReader) until either a full match of _pMatch is found or the buffer ends
		// with a partial match for _pMatch, or (differing from f_ReadFrontUntil above) the buffer ends.
		// Return value works the same as for f_FindFrontEx
		template <typename tf_FReader>
		inline EMatchResult f_ReadFrontUntilEx(uint8 const *_pMatch, umint _nMatchBytes, umint &o_iPos, DMibRunsGivenFunctionInPlace tf_FReader &&_fReader) const;

		EMatchResult f_StartsWithEx(uint8 const *_pMatch, umint _nMatchBytes);

	private:
		template <typename t_CInherit>
		friend struct TCBinaryStreamPagedByteVectorPtr;

		struct CPageSizeScope
		{
			CPageSizeScope(umint _PageSize);
			~CPageSizeScope();

		private:
			DMibThreadLocalScopeDebugMember;
		};

		struct CPageAllocator : public NMemory::CAllocator_Heap
		{
			DMibNamedAsMemberFunction only_parameters_aliased static void f_Free(void *_pBlock, umint _Size);

			static constexpr bool mc_bIsDefault = false;
		};

		uint8 *fp_InsertPage(bool _bFront);
		void fp_InsertWhenEmpty(uint8 const *_pPtr, umint _nBytes);
		inline void fp_GetPageInfo(umint _iPage, umint &o_PageSize, umint &o_iPageStart);

		NContainer::TCVector<NStorage::TCUniquePointer<uint8, CPageAllocator>> mp_Pages;
		umint mp_PageSize;
		umint mp_nBytes;
		umint mp_iFirstPageStart;
		umint mp_iLastPageEnd;
	};

	template <typename t_CInherit = NStream::CBinaryStreamLittleEndian>
	struct TCBinaryStreamPagedByteVector : public t_CInherit
	{
		DMibStreamImplementOperators(TCBinaryStreamPagedByteVector);

		TCBinaryStreamPagedByteVector(CPagedByteVector &_Buffer);
		~TCBinaryStreamPagedByteVector();
		void f_ResetStream();
		void f_Clear();
		void f_FeedBytes(void const *_pMem, umint _nBytes);
		void f_ConsumeBytes(void *_pMem, umint _nBytes);
		bool f_IsValid() const;
		bool f_IsAtEndOfStream() const;
		NStream::CFilePos f_GetPosition() const;
		void f_SetPosition(NStream::CFilePos _Pos);
		void f_SetPositionFromEnd(NStream::CFilePos _Pos);
		void f_AddPosition(NStream::CFilePos _Pos);
		bool f_IsValidReadPosition(NStream::CFilePos _Pos) const;
		void f_Flush(bool _bLocalCacheOnly);
		NStream::CFilePos f_GetLength() const;
		umint f_ContainerLengthLimit() const;
		void f_SetLength(NStream::CFilePos _Length);
		void f_SetCacheSize(umint _CacheSize);

	protected:
		void fp_SetPositionInternal(NStream::CFilePos _Pos);
		DMibStreamImplementProtected(TCBinaryStreamPagedByteVector);

		umint mp_Position;
		umint mp_Length;
		CPagedByteVector &mp_Buffer;

	private:
		TCBinaryStreamPagedByteVector(TCBinaryStreamPagedByteVector const &_Other) = delete;
		TCBinaryStreamPagedByteVector &operator = (TCBinaryStreamPagedByteVector const &_Other) = delete;
	};

	// Read-only stream that walks a CPagedByteVector in place. Caches the current page pointer
	// so single-page reads cost a bounds check + memcpy; multi-page reads loop over pages with
	// the cache updated after each crossed boundary. The stream optionally exposes a sub-range
	// of the buffer, so callers can frame messages without copying bytes out.
	template <typename t_CInherit = NStream::CBinaryStreamLittleEndian>
	struct TCBinaryStreamPagedByteVectorPtr : public t_CInherit
	{
		DMibStreamImplementOperators(TCBinaryStreamPagedByteVectorPtr);

		TCBinaryStreamPagedByteVectorPtr();
		~TCBinaryStreamPagedByteVectorPtr();

		// Open the stream over the entire buffer.
		void f_OpenRead(DMibKeepsArgument CPagedByteVector const &_Buffer);
		// Open the stream over a sub-range [_Offset, _Offset + _Length) of the buffer.
		void f_OpenRead(DMibKeepsArgument CPagedByteVector const &_Buffer, umint _Offset, umint _Length);

		void f_FeedBytes(void const *_pMem, umint _nBytes);
		void f_ConsumeBytes(void *_pMem, umint _nBytes);
		bool f_IsValid() const;
		bool f_IsAtEndOfStream() const;
		NStream::CFilePos f_GetPosition() const;
		void f_SetPosition(NStream::CFilePos _Pos);
		void f_SetPositionFromEnd(NStream::CFilePos _Pos);
		void f_AddPosition(NStream::CFilePos _Pos);
		bool f_IsValidReadPosition(NStream::CFilePos _Pos) const;
		void f_Flush(bool _bLocalCacheOnly);
		NStream::CFilePos f_GetLength() const;
		umint f_ContainerLengthLimit() const;
		void f_SetLength(NStream::CFilePos _Length);
		void f_SetCacheSize(umint _CacheSize);

	protected:
		void fp_SetPositionInternal(NStream::CFilePos _Pos);
		DMibStreamImplementProtected(TCBinaryStreamPagedByteVectorPtr);

		// Recomputes mp_iCurrentPage, mp_pCurrentPage and mp_nCurrentPageRemaining from mp_BaseOffset + mp_Position.
		// Performs a division by mp_PageSize to locate the page; used at open and after arbitrary seeks.
		void fp_RebuildPageCache();
		// Fast path for sequential page crossings: assumes mp_iCurrentPage is valid and advances by one.
		// Does no division.
		void fp_AdvanceToNextPage();

		CPagedByteVector const *mp_pBuffer = nullptr;
		umint mp_BaseOffset = 0;
		umint mp_Position = 0;
		umint mp_Length = 0;
		uint8 const *mp_pCurrentPage = nullptr;
		umint mp_nCurrentPageRemaining = 0;
		umint mp_iCurrentPage = 0;

	private:
		TCBinaryStreamPagedByteVectorPtr(TCBinaryStreamPagedByteVectorPtr const &_Other) = delete;
		TCBinaryStreamPagedByteVectorPtr &operator = (TCBinaryStreamPagedByteVectorPtr const &_Other) = delete;
	};
}

#include "Malterlib_Container_PagedByteVector.hpp"
