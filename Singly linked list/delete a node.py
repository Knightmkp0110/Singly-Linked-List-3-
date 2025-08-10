def deleteNode(head, x):
    if head is None:
        return None
    if x == 1:
        return head.next
    current = head
    count = 1
    while current and count < x - 1:
        current = current.next
        count += 1
    if current and current.next:
        current.next = current.next.next
    return head
