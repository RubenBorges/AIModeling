#include <iostream>
#include <string>
#include <vector>
#include <openvino/openvino.hpp>
#include <opencv2/opencv.hpp>

// Use the absolute paths you provided
const std::string model_path{"/home/boopy/intel/yolo26n_openvino_model/yolo26n.xml"};
const std::string image_path{"/home/boopy/Projects/sampleProject/input.jpg"};

int main() {
    try {
        ov::Core core;
        
        // 1. Load Model
        auto model = core.read_model(model_path);
        
        // 2. Compile Model (Try "GPU" if you have Intel Integrated Graphics!)
        auto compiled_model = core.compile_model(model, "CPU");
        auto infer_request = compiled_model.create_infer_request();

        // 3. Prepare image with error checking
        cv::Mat frame = cv::imread(image_path);
        if (frame.empty()) {
            std::cerr << "ERROR: Could not read image at: " << image_path << std::endl;
            return -1;
        }

        // Pre-processing: Resize to 640x640 and normalize to [0,1]
        cv::Mat blob = cv::dnn::blobFromImage(frame, 1.0/255.0, cv::Size(640, 640), cv::Scalar(), true);

        // 4. Set Input Tensor
        ov::Tensor input_tensor(ov::element::f32, {1, 3, 640, 640}, (float*)blob.data);
        infer_request.set_input_tensor(input_tensor);

        // 5. Run Inference
        infer_request.infer();

        // 6. Process Results
        auto output = infer_request.get_output_tensor();
        const float* detections = output.data<const float>();

        // Scaling factors (to map 640x640 detections back to original image size)
        float x_factor = static_cast<float>(frame.cols) / 640.0f;
        float y_factor = static_cast<float>(frame.rows) / 640.0f;

        int detection_count = 0;
        for (int i = 0; i < 300; ++i) {
            float confidence = detections[i * 6 + 4];

            if (confidence > 0.5) {
                detection_count++;
                
                // Get raw coordinates
                float x1 = detections[i * 6 + 0];
                float y1 = detections[i * 6 + 1];
                float x2 = detections[i * 6 + 2];
                float y2 = detections[i * 6 + 3];
                int class_id = static_cast<int>(detections[i * 6 + 5]);

                // Scale to original image dimensions
                int left = static_cast<int>(x1 * x_factor);
                int top = static_cast<int>(y1 * y_factor);
                int width = static_cast<int>((x2 - x1) * x_factor);
                int height = static_cast<int>((y2 - y1) * y_factor);

                // Draw Rectangle
                cv::Rect box(left, top, width, height);
                cv::rectangle(frame, box, cv::Scalar(0, 255, 0), 2);

                // Draw Label
                std::string label = "ID: " + std::to_string(class_id) + " " + std::to_string(confidence).substr(0, 4);
                cv::putText(frame, label, cv::Point(left, top - 10), cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
            }
        }

        std::cout << "Detected " << detection_count << " objects." << std::endl;

        // 7. Save and Display
        cv::imwrite("output_result.jpg", frame);
        std::cout << "Result saved as output_result.jpg" << std::endl;
        
        // Only try to show window if you have a display environment active
        // cv::imshow("YOLOv26 Detections", frame);
        // cv::waitKey(0);

    } catch (const std::exception& ex) {
        std::cerr << "Exception occurred: " << ex.what() << std::endl;
        return -1;
    }

    return 0;
}