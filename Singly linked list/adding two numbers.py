class Solution:
    def addTwoLists(self, head1, head2):
        def reverse(head):
            prev = None
            current = head
            while current:
                nxt = current.next
                current.next = prev
                prev = current
                current = nxt
            return prev

        head1 = reverse(head1)
        head2 = reverse(head2)
        carry = 0
        dummy = Node(0)
        temp = dummy
        while head1 or head2 or carry:
            val1 = head1.data if head1 else 0
            val2 = head2.data if head2 else 0
            total = val1 + val2 + carry
            carry = total // 10
            temp.next = Node(total % 10)
            temp = temp.next
            if head1:
                head1 = head1.next
            if head2:
                head2 = head2.next
        result = reverse(dummy.next)
        while result and result.data == 0 and result.next:
            result = result.next
        return result
