# Nightmare — 新 Session 精簡交接（2026-08-27）

> 開新 chat 時把本檔貼給 Agent，或說「依 docs/SESSION_HANDOFF.md 繼續」。

## 現況（一句）

**MaxStamina 預設 1000**（drain 仍 5/s ≈200s 純耗盡）；C1 Spec 已綠。下一刀：PIE 驗體感／§7.3，或美術換皮。

## C1 驗證（已過 Spec）

| 契約 | 結果 |
|------|------|
| 預設 ThirdPerson + Right，`SocketOffset.Y > 0` | Success |
| `ToggleCameraView` 1P↔3P，肩側不變 | Success |
| Left 肩 `Y` 取負 | Success |
| FirstPerson：臂長 0、眼高、藏 mesh | Success |

## PIE 備註

- **LMB** 沿相機方向射長條灰盒子彈（spd≈6000、dmg≈**50**＝Max/20）；敵人 debug 顯示 `HP cur/max`
- **V** 切 1P／3P；3P 預設右肩，準心不應被身體擋住。Details 可改 `CameraShoulder` 為 Left
- 玩家體力預設 **1000**；敵人 HP roll **50–700**（dmg≈50 時約 1–14 發，與舊 5/5–70 手感同級）
- P12 仍有效：Hover 球／Walk 方塊
- 牆要擋：`BP_GrayCube` → CubeMesh → **BlockAll** → Compile → Ctrl+S

## 站區高度

權威地面 `GS_LotPad`；`STATION_Z=100`；勿對齊 Landscape Z。

## 請你（下一 Session）

1. **PIE 驗體力體感**：HUD 應見 `1000`；純耗盡約 200s（SurviveDuration 120 可撐過）
2. **PIE 驗 §7.3**（若尚未）：主選單 → 開始遊戲 → 體力歸零 popup／倒數／繼續／回選單
3. 美術換皮
