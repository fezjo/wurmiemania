// 00881bd8 FUN_00881bd8 size=240

void FUN_00881bd8(int param_1,int param_2)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  bVar1 = DAT_00881cc8;
  if ((*(byte *)(param_1 + 0x11f) & 1) != 0) {
    bVar1 = DAT_00881ccc | DAT_00881cc8;
  }
  if ((*(byte *)(param_1 + 0x11f) & 0x10) != 0) {
    bVar1 = DAT_00881cd0 | bVar1;
  }
  if ((*(byte *)(param_1 + 0x11f) & 0x40) == 0) {
    local_14 = *(undefined4 *)(&DAT_008c38dc + (uint)*(byte *)(param_1 + 0x11e) * 4);
  }
  else {
    local_14 = 0;
  }
  if ((*(byte *)(param_1 + 0x11f) & 2) == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = 8;
  }
  if ((*(byte *)(param_1 + 0x11f) & 0x20) == 0) {
    local_18 = 0;
  }
  else {
    local_18 = 8;
  }
  FUN_0086dc5c(param_2,bVar1);
  FUN_0086d9d4(param_2,local_14);
  FUN_0086daac(param_2,*(undefined4 *)(&DAT_008c38f4 + (uint)*(byte *)(param_1 + 0x11d) * 4));
  FUN_0086db18(param_2,uVar2);
  FUN_0086da40(param_2,local_18);
  FUN_0086db84(param_2,*(undefined4 *)(param_1 + 300));
  FUN_0086dbf0(param_2,0);
  FUN_0086dcd4(param_2,*(undefined1 *)(param_1 + 0x11c));
  FUN_00881bb8(param_1);
  return;
}

