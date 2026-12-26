// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <Mib/Core/Core>

namespace NMib::NContainer
{
	template <typename t_CData>
	struct TCLinkedListMember;

	template <typename t_CData, typename t_CAllocator = NMib::NMemory::CAllocator_Heap>
	struct TCLinkedList;

	template <typename t_CNode, typename t_CAllocator>
	struct TCLinkedListNodeHandle;

	struct CLinkedListMemberBase
	{
		DMibListLinkDS_Link(CLinkedListMemberBase, m_ListLink);
	};

	template <typename t_CData>
	struct TCLinkedListMember final : public CLinkedListMemberBase
	{
		using CData = t_CData;

		~TCLinkedListMember();

	private:
		template <typename t_CData2, typename t_CAllocator2> friend struct TCLinkedList;
		template <typename t_CNode2, typename t_CAllocator2> friend struct TCLinkedListNodeHandle;

		TCLinkedListMember();
		TCLinkedListMember(t_CData &_Data);
		TCLinkedListMember(t_CData &&_Data);
		TCLinkedListMember(t_CData const &_Data);

		template <typename tf_CType, typename ...tfp_CParams, umint ...tfp_Indidies>
		TCLinkedListMember(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams, NMeta::TCIndices<tfp_Indidies...> const &_Indices);
		template <typename tf_CType, typename ...tfp_CParams>
		TCLinkedListMember(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams);

		inline_always static umint fsp_GetOffset();

		t_CData mp_Object;
	};

	template <typename t_CNode, typename t_CAllocator>
	struct TCLinkedListNodeHandle
	{
		using CNode = t_CNode;
		using CData = typename t_CNode::CData;
		using CAllocatorStore = TCConditional
			<
				!NTraits::cIsEmpty<t_CAllocator> && (!NTraits::cIsCopyConstructible<t_CAllocator> || t_CAllocator::mc_CanBeStatic)
				, t_CAllocator *
				, t_CAllocator
			>
		;

		TCLinkedListNodeHandle() = default;
		TCLinkedListNodeHandle(TCLinkedListNodeHandle &&_Other) noexcept;
		TCLinkedListNodeHandle(TCLinkedListNodeHandle const &_Other) = delete;
		~TCLinkedListNodeHandle();

		TCLinkedListNodeHandle &operator = (TCLinkedListNodeHandle &&_Other) noexcept;
		TCLinkedListNodeHandle &operator = (TCLinkedListNodeHandle const &_Other) = delete;

		[[nodiscard]] bool f_IsEmpty() const noexcept;
		[[nodiscard]] explicit operator bool () const noexcept;
		DMibReturnsPart() CData &f_Value() noexcept;
		DMibReturnsPart() CData const &f_Value() const noexcept;
		DMibReturnsPart() CData &operator * () noexcept;
		DMibReturnsPart() CData const &operator * () const noexcept;
		DMibReturnsPart() CData *operator -> () noexcept;
		DMibReturnsPart() CData const *operator -> () const noexcept;

	private:
		template <typename t_CData2, typename t_CAllocator2> friend struct TCLinkedList;

		TCLinkedListNodeHandle(t_CNode *_pNode, t_CAllocator &_Allocator);

		DMibReturnsReachable() t_CAllocator &fp_Allocator() const;

		DMibOwnedPart t_CNode *mp_pNode = nullptr;
		DMibNoUniqueAddress mutable CAllocatorStore mp_Allocator;
	};

	template <typename t_CData, typename t_CAllocator>
	struct DMibEntryContainer(t_CData) TCLinkedList
	{
		static_assert
			(
				requires
				{
					t_CAllocator::mc_CanBeStatic;
				}
				, "The allocator has to say whether its memory can lie inside it"
			)
		;

	private:
		// Declared before the public section, which uses them.
		using CMember = TCLinkedListMember<t_CData>;

		struct CAllocatorDisable : public NMemory::CAllocator_Base
		{
		};

		using CList = NMib::NIntrusive::TCDLinkList
			<
				CMember
				, CLinkedListMemberBase::CDLinkTranslatorm_ListLink
				, NMib::NIntrusive::CDLinkAggregateListNoPrevPtr
				, NMib::NIntrusive::CDLinkAggregateListNoPrevPtrList
				, false
				, CAllocatorDisable
			>
		;

		using CInternalIterator = typename CList::CIterator;

	public: // NOLINT(malterlib-member-order): the public declarations use the private CMember, CAllocatorDisable and CInternalIterator
		using CNodeHandle = TCLinkedListNodeHandle<CMember, t_CAllocator>;

		struct CIterator
		{
			CIterator();
			CIterator(TCLinkedList &_Map);
			DMibGivesEntry CIterator f_GetIterator() const;
			CIterator &operator = (TCLinkedList &_Map);
			inline_medium umint f_GetLen() const;
			DMibKeepsEntries inline_medium void f_Next();
			DMibKeepsEntries inline_medium void f_Prev();
			DMibRemovesEntries void f_Remove();
			DMibRemovesEntries CNodeHandle f_ExtractNode();
			inline_small t_CData *f_GetCurrent() const;
			DMibReturnsReachable() inline_small operator t_CData * () const;
			DMibReturnsReachable() inline_small t_CData *operator -> () const;
			DMibKeepsEntries inline_small void operator ++ ();
			DMibKeepsEntries inline_small void operator -- ();

		private:
			friend struct TCLinkedList;
			using CIntrusiveIterator = CInternalIterator;
			CIntrusiveIterator mp_Iter;
			TCLinkedList *mp_pLinkedList;
		};

		struct CIteratorConst
		{
			CIteratorConst() = default;
			CIteratorConst(DMibKeepsArgument TCLinkedList const &_Map);
			DMibGivesEntry CIteratorConst f_GetIterator() const;
			CIteratorConst &operator = (TCLinkedList const &_Map);
			inline_medium umint f_GetLen() const;
			DMibKeepsEntries inline_medium void f_Next();
			DMibKeepsEntries inline_medium void f_Prev();
			inline_small t_CData const *f_GetCurrent() const;
			DMibReturnsReachable() inline_small operator t_CData const * () const;
			DMibReturnsReachable() inline_small t_CData const *operator -> () const;
			DMibKeepsEntries inline_small void operator ++ ();
			DMibKeepsEntries inline_small void operator -- ();

		private:
			friend struct TCLinkedList;
			using CIntrusiveIterator = typename DMibListLinkAllocatorDS_IterConst_FromTemplate(CMember, m_ListLink, CAllocatorDisable);
			CIntrusiveIterator mp_Iter;
		};

		TCLinkedList();

		template <typename ...tfp_CParams>
		TCLinkedList(CAllocatorConstructTag const &_Allocator, tfp_CParams && ...p_Params);

		TCLinkedList(TCLinkedList &&_Other)
			requires (!t_CAllocator::mc_CanBeStatic)
		;
		TCLinkedList(TCLinkedList &&_Other)
			requires (!!t_CAllocator::mc_CanBeStatic)
		;
		TCLinkedList(std::initializer_list<t_CData> const &_Values);
		TCLinkedList(TCLinkedList const &_Other);
		~TCLinkedList();

		DMibRemovesEntries void f_Clear();
		TCLinkedList &operator = (TCLinkedList const &_Other);
		TCLinkedList &operator = (TCLinkedList &&_Other);
		DMibAddsEntry TCLinkedList &operator += (TCLinkedList const &_Other);
		DMibAddsEntry DMibReturnsPart() TCLinkedList &f_Insert(TCLinkedList const &_Other);

		template <typename tf_FCompare>
		DMibKeepsEntries void f_Sort(DMibRunsGivenFunctionInPlace tf_FCompare &&_fCompare);
		DMibKeepsEntries void f_Sort();

		CIteratorConst f_GetIterator() const;
		DMibGivesEntry CIterator f_GetIterator();
		CIteratorConst f_GetIteratorLast() const;
		DMibGivesEntry CIterator f_GetIteratorLast();

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData &_ToInsert, CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData &&_ToInsert, CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData const &_ToInsert, CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(DMibUnlinksEntry t_CData *_pToInsert, CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData const *_pToInsert, CIterator const &_InsertAfter);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert, CIterator const &_InsertAfter);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(DMibCastsAwayConst t_CData const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData &_ToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData &&_ToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData const &_ToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(DMibUnlinksEntry t_CData *_pToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(t_CData const *_pToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert, DMibCastsAwayConst t_CData const &_InsertAfter);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(CIterator const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData &_ToInsert, CIterator const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData &&_ToInsert, CIterator const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData const &_ToInsert, CIterator const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(DMibUnlinksEntry t_CData *_pToInsert, CIterator const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData const *_pToInsert, CIterator const &_InsertBefore);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert, CIterator const &_InsertBefore);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(DMibCastsAwayConst t_CData const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData &_ToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData &&_ToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData const &_ToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(DMibUnlinksEntry t_CData *_pToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(t_CData const *_pToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertBefore(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert, DMibCastsAwayConst t_CData const &_InsertBefore);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert(t_CData &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert(DMibKeepsCopyOfArgument t_CData &&_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert(t_CData const &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert();

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry t_CData &f_Push(t_CData &_ToInsert);
		DMibAddsEntry t_CData &f_Push(t_CData &&_ToInsert);
		DMibAddsEntry t_CData &f_Push(t_CData const &_ToInsert);

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry t_CData &f_Push(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst(t_CData &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst(t_CData &&_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst(t_CData const &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst();

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertLast(t_CData &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertLast(t_CData &&_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertLast(t_CData const &_ToInsert);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertLast();

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertLast(TCConstruct<tf_CType, tfp_CParams...> &&_ToInsert);

		/////////////////////////////////////////////////////////////////////////////////////////////

		DMibRemovesEntries void f_Remove(DMibUnlinksEntry t_CData &_Member); // _Member must be a reference to a value currently IN the list!
		DMibRemovesEntries t_CData f_PopFirst();
		DMibRemovesEntries t_CData f_PopLast();
		DMibRemovesEntries t_CData f_Pop();

		DMibRemovesEntries CNodeHandle f_Extract(DMibUnlinksEntry t_CData &_Member);
		DMibAddsEntry DMibReturnsPart() t_CData &f_Insert(CNodeHandle &&_Handle);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertAfter(CNodeHandle &&_Handle, CIterator const &_InsertAfter);
		DMibAddsEntry DMibReturnsPart() t_CData &f_InsertFirst(CNodeHandle &&_Handle);

		DMibGivesEntry DMibReturnsPart() t_CData &f_GetFirst();
		DMibReturnsPart() t_CData const &f_GetFirst() const;
		DMibGivesEntry DMibReturnsPart() t_CData &f_GetLast();
		DMibReturnsPart() t_CData const &f_GetLast() const;

		bool f_IsEmpty() const;
		bool f_HasSingleEntry() const;
		bool f_HasMoreThanOneEntry() const;
		umint f_GetLen() const;

		bool operator == (TCLinkedList const &_Other) const noexcept(noexcept(fg_GetType<t_CData const &>() == fg_GetType<t_CData const &>()));
		auto operator <=> (TCLinkedList const &_Other) const noexcept(noexcept(fg_GetType<t_CData const &>() <=> fg_GetType<t_CData const &>()));

		static t_CData *fs_GetPrev(t_CData &_Current);
		static t_CData *fs_GetNext(t_CData &_Current);
		static t_CData const *fs_GetPrev(t_CData const &_Current);
		static t_CData const *fs_GetNext(t_CData const &_Current);

	private:
		using CTranslator = typename CList::CTranslator;
		using COffset = typename CList::COffset;
		using CLink = typename CList::CLink;

		struct CLocalData : public t_CAllocator
		{
			CLocalData();
			CLocalData(CLocalData &&_Other);
			template <typename ...tfp_CParams>
			CLocalData(CAllocatorConstructTag const &_Allocator, tfp_CParams && ...p_Params);
			CLocalData &operator = (CLocalData &&_Other) = default;

			DMibOwnsLinked CList m_List;
		};

		template <typename tf_CType, typename ...tfp_CParams>
		DMibAddsEntry DMibFreshStorage CMember *fp_Create(TCConstruct<tf_CType, tfp_CParams...> &&_CreateParams)
			requires (NTraits::cIsSame<tf_CType, t_CData> || NTraits::cIsVoid<tf_CType>) // Cannot override creation type
		;

		DMibAddsEntry DMibFreshStorage CMember *fp_Create(DMibKeepsCopyOfArgument t_CData &_ToInsert);
		DMibAddsEntry DMibFreshStorage CMember *fp_Create(DMibKeepsCopyOfArgument t_CData &&_ToInsert);
		DMibAddsEntry DMibFreshStorage CMember *fp_Create(t_CData const &_ToInsert);
		DMibAddsEntry DMibFreshStorage CMember *fp_Create();

		DMibKeepsEntries DMibUnverified inline_always static CMember *fsp_MemberFromData(DMibReturnsPart() t_CData &_Data);
		DMibKeepsEntries DMibUnverified inline_always static CMember *fsp_MemberFromData(DMibReturnsPart() DMibCastsAwayConst t_CData const &_Data);

		DMibAddsEntry void fp_CopyFrom(TCLinkedList const &_Container);

		CLocalData mp_Data;
	};
}

#ifndef DMibPNoShortCuts
using namespace NMib::NContainer;
#endif

#include "Malterlib_Container_LinkedList.hpp"
