// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "Malterlib_Container_SharedByteVector.h"

namespace NMib::NContainer
{
	namespace
	{
		struct CVectorOwner final : CVirtualDestroyBase
		{
			CVectorOwner(CIOByteVector &&_Vector);

			CIOByteVector m_Vector;
		};

		CVectorOwner::CVectorOwner(CIOByteVector &&_Vector)
			: m_Vector(fg_Move(_Vector))
		{
		}

		struct CSharedVectorOwner final : CVirtualDestroyBase
		{
			CSharedVectorOwner(NStorage::TCSharedPointer<CIOByteVector const> &&_pVector);

			NStorage::TCSharedPointer<CIOByteVector const> m_pVector;
		};

		CSharedVectorOwner::CSharedVectorOwner(NStorage::TCSharedPointer<CIOByteVector const> &&_pVector)
			: m_pVector(fg_Move(_pVector))
		{
		}

		// Keeping the vector header out of the allocation avoids rounding a power-of-two payload up to the next size class.
		struct CRawBytesOwner final : CVirtualDestroyBase
		{
			~CRawBytesOwner() override;

			uint8 *m_pData = nullptr;
			umint m_nBytes = 0;
		};

		CRawBytesOwner::~CRawBytesOwner()
		{
			if (m_pData)
				NMemory::CDefaultAllocator::f_Free(m_pData, m_nBytes);
		}
	}

	// o_pWritable may only be used to fill the allocation before the returned view is shared.
	CSharedByteVector CSharedByteVector::fs_AllocateExact(umint _nBytes, uint8 * &o_pWritable)
	{
		NStorage::TCSharedPointer<CRawBytesOwner> pOwner = fg_Construct();
		pOwner->m_pData = (uint8 *)NMemory::CDefaultAllocator::f_Alloc(_nBytes);
		pOwner->m_nBytes = _nBytes;

		o_pWritable = pOwner->m_pData;

		CSharedByteVector Result;
		Result.mp_pData = pOwner->m_pData;
		Result.mp_nBytes = _nBytes;
		Result.mp_pOwner = pOwner.f_ShareAsConst();
		return Result;
	}

	CSharedByteVector::CSharedByteVector(CIOByteVector &&_Vector)
	{
		NStorage::TCSharedPointer<CVectorOwner> pOwner = fg_Construct(fg_Move(_Vector));

		mp_pData = pOwner->m_Vector.f_GetArray();
		mp_nBytes = pOwner->m_Vector.f_GetLen();
		mp_pOwner = pOwner.f_ShareAsConst();
	}

	CSharedByteVector::CSharedByteVector(NStorage::TCSharedPointer<CIOByteVector const> &&_pVector)
	{
		if (!_pVector)
			return;

		mp_pData = _pVector->f_GetArray();
		mp_nBytes = _pVector->f_GetLen();

		NStorage::TCSharedPointer<CSharedVectorOwner> pOwner = fg_Construct(fg_Move(_pVector));
		mp_pOwner = pOwner.f_ShareAsConst();
	}

	CSharedByteVector::CSharedByteVector(NStorage::TCSharedPointer<CIOByteVector const> const &_pVector)
		: CSharedByteVector(NStorage::TCSharedPointer<CIOByteVector const>(_pVector))
	{
	}

	CSharedByteVector::CSharedByteVector(DMibKeepsArgument void const *_pData, umint _nBytes, NStorage::TCSharedPointer<CVirtualDestroyBase const> &&_pOwner)
		: mp_pData((uint8 const *)_pData)
		, mp_nBytes(_nBytes)
		, mp_pOwner(fg_Move(_pOwner))
	{
	}

	// Views [_Offset, _Offset + _nBytes); the range must be within the buffer.
	CSharedByteVector::CSharedByteVector(NStorage::TCSharedPointer<CIOByteVector const> const &_pVector, umint _Offset, umint _nBytes)
	{
		DMibFastCheck(_pVector && _Offset <= _pVector->f_GetLen() && _nBytes <= _pVector->f_GetLen() - _Offset);

		// An empty vector has no array; offsetting it would be undefined even at zero
		uint8 const *pArray = _pVector->f_GetArray();
		mp_pData = pArray ? pArray + _Offset : nullptr;
		mp_nBytes = _nBytes;

		NStorage::TCSharedPointer<CSharedVectorOwner> pOwner = fg_Construct(NStorage::TCSharedPointer<CIOByteVector const>(_pVector));
		mp_pOwner = pOwner.f_ShareAsConst();
	}

	CSharedByteVector::CSharedByteVector(CSharedByteVector const &_Other, umint _Offset, umint _nBytes)
		: mp_nBytes(_nBytes)
		, mp_pOwner(_Other.mp_pOwner)
	{
		DMibFastCheck(_Offset <= _Other.mp_nBytes && _nBytes <= _Other.mp_nBytes - _Offset);

		// Validate the offset before forming a pointer beyond the view.
		mp_pData = _Other.mp_pData ? _Other.mp_pData + _Offset : nullptr;
	}

	// Clear the source pointer and length as well as its owner so a moved-from view cannot report inaccessible bytes.
	CSharedByteVector::CSharedByteVector(CSharedByteVector &&_Other)
		: mp_pData(_Other.mp_pData)
		, mp_nBytes(_Other.mp_nBytes)
		, mp_pOwner(fg_Move(_Other.mp_pOwner))
	{
		_Other.mp_pData = nullptr;
		_Other.mp_nBytes = 0;
	}

	CSharedByteVector &CSharedByteVector::operator = (CSharedByteVector const &_Other)
	{
		// Retain the source before releasing the destination: they may be the same last owner.
		auto pOwner = _Other.mp_pOwner;

		mp_pData = _Other.mp_pData;
		mp_nBytes = _Other.mp_nBytes;
		mp_pOwner = fg_Move(pOwner);

		return *this;
	}

	CSharedByteVector &CSharedByteVector::operator = (CSharedByteVector &&_Other)
	{
		mp_pData = _Other.mp_pData;
		mp_nBytes = _Other.mp_nBytes;
		mp_pOwner = fg_Move(_Other.mp_pOwner);
		_Other.mp_pData = nullptr;
		_Other.mp_nBytes = 0;

		return *this;
	}

	uint8 const *CSharedByteVector::f_GetArray() const
	{
		return mp_pData;
	}

	umint CSharedByteVector::f_GetLen() const
	{
		return mp_nBytes;
	}

	bool CSharedByteVector::f_IsEmpty() const
	{
		return mp_nBytes == 0;
	}

	// An empty view can still retain a buffer.
	bool CSharedByteVector::f_HasBuffer() const
	{
		return (bool)mp_pOwner;
	}

	void CSharedByteVector::f_Clear()
	{
		mp_pOwner.f_Clear();
		mp_pData = nullptr;
		mp_nBytes = 0;
	}

	bool CSharedByteVector::operator == (CSharedByteVector const &_Other) const
	{
		if (mp_pData == _Other.mp_pData && mp_nBytes == _Other.mp_nBytes)
			return true;

		if (mp_nBytes != _Other.mp_nBytes)
			return false;

		uint8 const *pThis = mp_pData;
		uint8 const *pOther = _Other.mp_pData;
		for (umint iByte = 0; iByte < mp_nBytes; ++iByte)
		{
			if (pThis[iByte] != pOther[iByte])
				return false;
		}

		return true;
	}

	// Appends adjacent bytes with the same owner; an empty _Next succeeds unchanged. Otherwise returns false without changing either view.
	bool CSharedByteVector::f_TryAppendContiguous(CSharedByteVector const &_Next)
	{
		if (!_Next.mp_nBytes)
			return true;

		if (mp_pOwner.f_Get() != _Next.mp_pOwner.f_Get() || !mp_pOwner)
			return false;

		if (mp_pData + mp_nBytes != _Next.mp_pData)
			return false;

		mp_nBytes += _Next.mp_nBytes;
		return true;
	}
}
