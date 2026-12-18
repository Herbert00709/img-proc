import cv2
import numpy as np
import time
import concurrent.futures

frame_dist = 1
core_amount = 4
# Function to add pixel values of two consecutive frames
def process_frame(frame1, frame2):
    # Ensure frames have the same dimensions
    assert frame1.shape == frame2.shape, "Frames must have the same dimensions"

    frame2 = cv2.bitwise_not(frame2)
    frame1 = np.multiply(frame1, 0.5).astype(np.uint8)
    frame2 = np.multiply(frame2, 0.5).astype(np.uint8)
    result_frame = np.add(frame1, frame2)
    # result_frame = np.add(result_frame, -0.5).astype(np.uint8)
    # result_frame = np.multiply(result_frame, 0.5).astype(np.uint8)
    result_frame = np.add(result_frame, -126).astype(np.uint8)
    result_frame = np.multiply(result_frame, 2).astype(np.uint8)
    # result_frame = cv2.bitwise_not(result_frame)
    return result_frame

# Input and output video file paths
input_file_path = 'bad_apple.mp4'
output_file_path = 'out.mp4'

# Open input video
cap = cv2.VideoCapture(input_file_path)

# Get video properties
fps = int(cap.get(cv2.CAP_PROP_FPS))
width = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH))
height = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT))
total_frames = int(cap.get(cv2.CAP_PROP_FRAME_COUNT))

# Create VideoWriter object for output video
fourcc = cv2.VideoWriter_fourcc(*'mp4v')  # You can choose other codecs based on your system
out = cv2.VideoWriter(output_file_path, fourcc, fps, (width, height), isColor=True)

prev_frame = None
# Process each pair of consecutive frames and write to output video
start_ETA = time.time()
while cap.isOpened():
    start_time = time.time()
    
    frame_number = int(cap.get(cv2.CAP_PROP_POS_FRAMES))
    

    
    with concurrent.futures.ThreadPoolExecutor() as executor:
        pool = []
        for i in range(frame_number, core_amount + frame_number):
            cap.set(cv2.CAP_PROP_POS_FRAMES, i)
            ret1, frame = cap.read()
            if not ret1:
                break
            cap.set(cv2.CAP_PROP_POS_FRAMES, i - frame_dist)# Read the frame that is k frames behind the current frame
            ret1, frame_dist_behind = cap.read()
            cap.set(cv2.CAP_PROP_POS_FRAMES, i + 1)  # Reset position
            if frame_dist_behind is None:
                break  # Break the loop if we can't read a frame k frames behind

            pool.append(executor.submit(process_frame, frame, frame_dist_behind))


        for i in range(frame_number, core_amount + frame_number):
            out.write(pool[i-frame_number].result())
    # frame_number += 7
    cap.set(cv2.CAP_PROP_POS_FRAMES, frame_number + core_amount)

    end_time = time.time()
    elapsed_time = end_time - start_time
    ETA_time = end_time - start_ETA
    ETA = (total_frames - frame_number)*ETA_time/max(frame_number, 1)

    print(f"F: {frame_number}/{total_frames} T: {elapsed_time/core_amount:.4f}s ETA: {ETA:.0f}s Tt: {ETA_time:.0f}s")

# Release resources
cap.release()
out.release()
cv2.destroyAllWindows()
