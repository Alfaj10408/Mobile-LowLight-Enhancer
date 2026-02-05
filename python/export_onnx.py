"""
ONNX Export Script for Low-Light Enhancement Model

Defines a lightweight neural network for low-light image enhancement
and exports it to ONNX format for mobile / on-device inference
(e.g., Android NDK with ONNX Runtime).

This script focuses on deployment readiness rather than model accuracy.
"""

import torch
import torch.nn as nn
import os


class LowLightEnhancerNet(nn.Module):
    """
    Lightweight CNN for low-light enhancement.

    Designed to be small, fast, and mobile-friendly.
    """

    def __init__(self):
        super().__init__()

        self.net = nn.Sequential(
            nn.Conv2d(3, 16, kernel_size=3, padding=1),
            nn.ReLU(inplace=True),

            nn.Conv2d(16, 16, kernel_size=3, padding=1),
            nn.ReLU(inplace=True),

            nn.Conv2d(16, 3, kernel_size=3, padding=1),
            nn.Sigmoid()  # Output normalized to [0, 1]
        )

    def forward(self, x: torch.Tensor) -> torch.Tensor:
        return self.net(x)


def export_to_onnx(
    output_path: str = "../models/low_light_enhancer.onnx",
    input_size: int = 256
):
    device = "cpu"
    model = LowLightEnhancerNet().to(device)
    model.eval()

    # Dummy input for tracing
    dummy_input = torch.randn(
        1, 3, input_size, input_size, device=device
    )

    os.makedirs(os.path.dirname(output_path), exist_ok=True)

    torch.onnx.export(
        model,
        dummy_input,
        output_path,
        export_params=True,
        opset_version=12,
        do_constant_folding=True,
        input_names=["input"],
        output_names=["output"],
        dynamic_axes={
            "input": {0: "batch_size", 2: "height", 3: "width"},
            "output": {0: "batch_size", 2: "height", 3: "width"}
        }
    )

    print(f"[ONNX Export] Model exported to {output_path}")


if __name__ == "__main__":
    export_to_onnx()
