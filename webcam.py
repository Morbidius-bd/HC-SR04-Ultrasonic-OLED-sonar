import cv2

cap = cv2.VideoCapture(0)
cv2.namedWindow("test")

while True:
    success, frame = cap.read()
    if not success:
        break

    # 2. mirrors webcam video horizontally so moving your hand left or right moves the cursor in that same direction
    frame = cv2.flip(frame, 1)

    # 3. So Python actually draws the video frame on the screen
    cv2.imshow("test", frame) # inside the loop to actually paint the webcam video into that window.

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()