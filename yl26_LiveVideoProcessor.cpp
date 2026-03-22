#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>

#include <openvino/openvino.hpp>
#include <opencv2/opencv.hpp>

namespace {

constexpr char kModelPath[] = "/home/boopy/intel/yolo26n_openvino_model/yolo26n.xml";
constexpr char kDeviceName[] = "AUTO";
constexpr char kWindowTitle[] = "YOLOv26 Arch Linux Live";

constexpr int kCameraIndex = 0;
constexpr int kInputWidth = 640;
constexpr int kInputHeight = 640;
constexpr int kDetectionStride = 6;
constexpr float kConfidenceThreshold = 0.45F;

struct FrameProcessingResult {
    double inference_ms{};
    int drawn_detection_count{};
};

ov::InferRequest create_infer_request() {
    ov::Core core;
    auto model = core.read_model(kModelPath);

    // Use "AUTO" to let OpenVINO pick the best available hardware.
    auto compiled_model = core.compile_model(model, kDeviceName);
    return compiled_model.create_infer_request();
}

cv::Mat make_blob(const cv::Mat& frame) {
    return cv::dnn::blobFromImage(
        frame,
        1.0 / 255.0,
        cv::Size(kInputWidth, kInputHeight),
        cv::Scalar(),
        true,
        false);
}

size_t get_detection_count(const ov::Tensor& output_tensor) {
    const size_t output_size = output_tensor.get_size();
    if (output_size < static_cast<size_t>(kDetectionStride) ||
        output_size % static_cast<size_t>(kDetectionStride) != 0U) {
        throw std::runtime_error(
            "Unexpected output tensor size: " + std::to_string(output_size));
    }

    return output_size / static_cast<size_t>(kDetectionStride);
}

bool try_make_box(const cv::Mat& frame,
                  float x1,
                  float y1,
                  float x2,
                  float y2,
                  float x_factor,
                  float y_factor,
                  cv::Rect& out_box) {
    const int left = std::clamp(static_cast<int>(x1 * x_factor), 0, frame.cols - 1);
    const int top = std::clamp(static_cast<int>(y1 * y_factor), 0, frame.rows - 1);
    const int right = std::clamp(static_cast<int>(x2 * x_factor), 0, frame.cols - 1);
    const int bottom = std::clamp(static_cast<int>(y2 * y_factor), 0, frame.rows - 1);

    if (right <= left || bottom <= top) {
        return false;
    }

    out_box = cv::Rect(left, top, right - left, bottom - top);
    return true;
}

void draw_overlay(cv::Mat& frame, double inference_ms, int detection_count) {
    cv::putText(frame,
                cv::format("Inference: %.1f ms", inference_ms),
                cv::Point(20, 40),
                cv::FONT_HERSHEY_SIMPLEX,
                0.7,
                cv::Scalar(0, 0, 255),
                2);

    cv::putText(frame,
                cv::format("Detections: %d", detection_count),
                cv::Point(20, 75),
                cv::FONT_HERSHEY_SIMPLEX,
                0.7,
                cv::Scalar(0, 255, 255),
                2);
}

int draw_detections(cv::Mat& frame, const ov::Tensor& output_tensor) {
    const float* detections = output_tensor.data<const float>();
    const size_t detection_count_total = get_detection_count(output_tensor);
    const float x_factor = static_cast<float>(frame.cols) / static_cast<float>(kInputWidth);
    const float y_factor = static_cast<float>(frame.rows) / static_cast<float>(kInputHeight);

    int drawn_detection_count = 0;
    for (size_t i = 0; i < detection_count_total; ++i) {
        const size_t base = i * static_cast<size_t>(kDetectionStride);
        const float confidence = detections[base + 4];

        if (confidence < kConfidenceThreshold) {
            continue;
        }

        cv::Rect box;
        if (!try_make_box(frame,
                          detections[base + 0],
                          detections[base + 1],
                          detections[base + 2],
                          detections[base + 3],
                          x_factor,
                          y_factor,
                          box)) {
            continue;
        }

        ++drawn_detection_count;
        cv::rectangle(frame, box, cv::Scalar(0, 255, 0), 2);
    }

    return drawn_detection_count;
}

FrameProcessingResult process_frame(cv::Mat& frame, ov::InferRequest& infer_request) {
    cv::Mat blob = make_blob(frame);

    ov::Tensor input_tensor(
        ov::element::f32,
        {1, 3, static_cast<size_t>(kInputHeight), static_cast<size_t>(kInputWidth)},
        blob.ptr<float>());
    infer_request.set_input_tensor(input_tensor);

    const auto start = std::chrono::steady_clock::now();
    infer_request.infer();
    const auto end = std::chrono::steady_clock::now();

    const auto output_tensor = infer_request.get_output_tensor();
    const int drawn_detection_count = draw_detections(frame, output_tensor);
    const double inference_ms = std::chrono::duration<double, std::milli>(end - start).count();

    return {inference_ms, drawn_detection_count};
}

} // namespace

int main() {
    try {
        auto infer_request = create_infer_request();

        cv::VideoCapture cap(kCameraIndex);
        if (!cap.isOpened()) {
            std::cerr << "ERROR: Cannot open webcam at index " << kCameraIndex << std::endl;
            return -1;
        }

        std::cout << "Starting live inference. Press 'q' to quit." << std::endl;

        cv::Mat frame;
        while (true) {
            if (!cap.read(frame)) {
                std::cerr << "ERROR: Failed to read a frame from the webcam." << std::endl;
                break;
            }

            if (frame.empty()) {
                std::cerr << "ERROR: Captured an empty frame." << std::endl;
                break;
            }

            const FrameProcessingResult result = process_frame(frame, infer_request);
            draw_overlay(frame, result.inference_ms, result.drawn_detection_count);

            cv::imshow(kWindowTitle, frame);
            if (cv::waitKey(1) == 'q') {
                break;
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "ERROR: " << ex.what() << std::endl;
        return -1;
    }

    return 0;
}
