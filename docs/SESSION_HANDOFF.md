# Nightmare — 新 Session 精簡交接（2026-08-27）

> 開新 chat 時把本檔貼給 Agent，或說「依 docs/SESSION_HANDOFF.md 繼續」。

## 現況（一句）

**C1 視角切換已落地**（預設第三人稱右肩偏移；**V** 切第一人稱）。下一刀：PIE 驗 C1／§7.3，或美術換皮。

## PIE 備註

- **LMB** 沿相機方向射長條灰盒子彈（spd≈6000、dmg≈5）；敵人 debug 顯示 `HP cur/max`
- **V** 切 1P／3P；3P 預設右肩，準心不應被身體擋住。Details 可改 `CameraShoulder` 為 Left
- 預設 HP roll **5–70**；dmg=5 時約 1–14 發擊殺
- P12 仍有效：Hover 球／Walk 方塊
- 牆要擋：`BP_GrayCube` → CubeMesh → **BlockAll** → Compile → Ctrl+S

## 站區高度

權威地面 `GS_LotPad`；`STATION_Z=100`；勿對齊 Landscape Z。

## 請你（下一 Session）

1. **PIE 驗 C1**：▶ 進關後瞄準不擋；**V** → 1P 看不到自己灰盒且可射；再 **V** 回 3P
2. **PIE 驗 §7.3**（若尚未）：主選單 → 開始遊戲 → 體力歸零 popup／倒數／繼續／回選單
3. 美術換皮
