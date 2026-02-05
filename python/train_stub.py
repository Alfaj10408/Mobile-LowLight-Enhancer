"""
Training Stub for Low-Light Enhancement Model

This script represents an early experimental training setup for a
lightweight low-light image enhancement network.

NOTE:
- This is a simplified stub intended to demonstrate training flow.
- Dataset loading and advanced losses are intentionally minimal.
- The trained model is later exported to ONNX for mobile inference.
"""

import torch
import torch.nn as nn
import torch.optim as optim
from torch.utils.data import Dataset, DataLoader
import numpy as np


# --------------------------------------------------
# Dummy Dataset
# --------------------------------------------------

class DummyLowLightDataset(Dataset):
    """
    Simulated low-light dataset.

    Generates random low-light images and corresponding
    pseudo ground-truth targets.
    """

    def __init__(self, length: int = 500, image_size: int = 256):
        self.length = length
        self.image_size = image_size

    def __len__(self):
        return self.length

    def __getitem__(self, idx):
        # Simulated low-light input
        low_light = torch.rand(3, self.image_size, self.image_size) * 0.4

        # Simulated "enhanced" target
        target = torch.clamp(low_light * 2.5, 0.0, 1.0)

        return low_light, target


# --------------------------------------------------
# Lightweight Enhancement Network
# --------------------------------------------------

class LowLightEnhancerNet(nn.Module):
    """
    Lightweight CNN for low-light image enhancement.
    """

    def __init__(self):
        super().__init__()

        self.net = nn.Sequential(
            nn.Conv2d(3, 16, kernel_size=3, padding=1),
            nn.ReLU(inplace=True),

            nn.Conv2d(16, 16, kernel_size=3, padding=1),
            nn.ReLU(inplace=True),

            nn.Conv2d(16, 3, kernel_size=3, padding=1),
            nn.Sigmoid()
        )

    def forward(self, x):
        return self.net(x)


# --------------------------------------------------
# Training Loop
# --------------------------------------------------

def train():
    device = "cuda" if torch.cuda.is_available() else "cpu"

    dataset = DummyLowLightDataset()
    dataloader = DataLoader(dataset, batch_size=8, shuffle=True)

    model = LowLightEnhancerNet().to(device)
    optimizer = optim.Adam(model.parameters(), lr=1e-3)
    criterion = nn.L1Loss()

    print("[Training] Starting low-light enhancement training stub")

    num_epochs = 5
    for epoch in range(num_epochs):
        epoch_loss = 0.0

        for low_light, target in dataloader:
            low_light = low_light.to(device)
            target = target.to(device)

            output = model(low_light)
            loss = criterion(output, target)

            optimizer.zero_grad()
            loss.backward()
            optimizer.step()

            epoch_loss += loss.item()

        avg_loss = epoch_loss / len(dataloader)
        print(f"[Training] Epoch {epoch + 1}/{num_epochs} - Loss: {avg_loss:.4f}")

    # Save checkpoint (optional, early experiment style)
    torch.save(
        model.state_dict(),
        "low_light_enhancer_stub.pth"
    )

    print("[Training] Training stub completed")
    print("[Training] Model checkpoint saved as low_light_enhancer_stub.pth")


if __name__ == "__main__":
    train()
