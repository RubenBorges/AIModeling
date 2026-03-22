#include <iostream>
#include <string>
#include <openvino/openvino.hpp>
#include <opencv2/opencv.hpp>

const std::string model_path{"/home/boopy/intel/yolo26n_openvino_model/yolo26n.xml"};

int main() {
    try {
        ov::Core core;
        auto model = core.read_model(model_path);

        // Use "AUTO" to let OpenVINO pick the best hardware (NPU > GPU > CPU)
        auto compiled_model = core.compile_model(model, "AUTO");
        auto infer_request = compiled_model.create_infer_request();

        // 0 is usually the default system webcam (/dev/video0)
        cv::VideoCapture cap(0);
        if (!cap.isOpened()) {
            std::cerr << "ERROR: Cannot open webcam" << std::endl;
            return -1;
        }

        cv::Mat frame;
        std::cout << "Starting live inference. Press 'q' to quit." << std::endl;

        while (true) {
            cap >> frame; // Capture new frame
            if (frame.empty()) break;

            // 1. Pre-process (Resize to 640x640)
            cv::Mat blob = cv::dnn::blobFromImage(frame, 1.0/255.0, cv::Size(640, 640), cv::Scalar(), true);

            // 2. Inference
            ov::Tensor input_tensor(ov::element::f32, {1, 3, 640, 640}, (float*)blob.data);
            infer_request.set_input_tensor(input_tensor);

            auto start = std::chrono::steady_clock::now();
            infer_request.infer();
            auto end = std::chrono::steady_clock::now();

            // 3. Post-process (Scaling back to frame size)
            auto output = infer_request.get_output_tensor();
            const float* detections = output.data<const float>();
            float x_factor = (float)frame.cols / 640.0f;
            float y_factor = (float)frame.rows / 640.0f;

            for (int i = 0; i < 300; ++i) {
                float confidence = detections[i * 6 + 4];
                if (confidence > 0.45) { // Score threshold
                    int left = (int)(detections[i * 6 + 0] * x_factor);
                    int top  = (int)(detections[i * 6 + 1] * y_factor);
                    int right = (int)(detections[i * 6 + 2] * x_factor);
                    int bottom = (int)(detections[i * 6 + 3] * y_factor);

                    cv::rectangle(frame, cv::Rect(left, top, right - left, bottom - top), cv::Scalar(0, 255, 0), 2);
                }
            }

            // Calculate and display FPS
            double ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            cv::putText(frame, "Inference: " + std::to_string((int)ms) + "ms", cv::Point(20, 40),
                        cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);

            cv::imshow("YOLOv26 Arch Linux Live", frame);
            if (cv::waitKey(1) == 'q') break;
        }
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << std::endl;
    }
    return 0;
}
