class Solution:
    def removeLoop(self, head):
        slow = head
        fast = head
        loop_found = False
        while fast and fast.next:
            slow = slow.next
            fast = fast.next.next
            if slow == fast:
                loop_found = True
                break
        if not loop_found:
            return
        slow = head
        if slow != fast:
            while slow.next != fast.next:
                slow = slow.next
                fast = fast.next
        else:
            while fast.next != slow:
                fast = fast.next
        fast.next = None
