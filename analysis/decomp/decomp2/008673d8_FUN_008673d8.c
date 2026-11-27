// 008673d8 FUN_008673d8 size=540

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008673d8(float *param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int *in_FS_OFFSET;
  int in_stack_ffffffb0;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  int iStack_40;
  int local_24;
  float *local_20;
  int local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  undefined4 local_8;
  
  iStack_40 = (int)register0x00000010 + -4;
  local_20 = (float *)0x0;
  local_24 = 0;
  puStack_44 = &LAB_008675f4;
  puStack_48 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_48;
  local_8 = param_2;
  FUN_00805c28(param_3,(int)PTR_DAT_00867090);
  if ((param_1 != (float *)0x0) && (0 < local_8)) {
    local_1c = local_8 + -1;
    FUN_00805c1c((int *)&local_20,(int)PTR_DAT_008673b8,1,local_8);
    *local_20 = (param_1[1] - *param_1) * _DAT_00867604;
    local_20[local_1c] = (param_1[local_1c] - param_1[local_1c + -1]) * _DAT_00867604;
    iVar2 = local_1c + -1;
    if (0 < iVar2) {
      iVar1 = 1;
      do {
        local_20[iVar1] = (param_1[iVar1 + 1] - param_1[iVar1 + -1]) * _DAT_00867604;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_00805c1c(&local_24,(int)PTR_DAT_008673b8,1,local_8);
    iVar2 = local_24;
    in_stack_ffffffb0 = FUN_00805a68(local_24);
    iVar1 = FUN_00805a68((int)local_20);
    FUN_00867164(local_20,iVar1,local_8,in_stack_ffffffb0,iVar2);
    FUN_00805c1c(param_3,(int)PTR_DAT_00867090,1,local_1c);
    if (-1 < local_1c + -1) {
      iVar1 = 0;
      iVar2 = local_1c;
      do {
        local_c = param_1[iVar1];
        local_10 = *(float *)(local_24 + iVar1 * 4);
        local_14 = ((param_1[iVar1 + 1] - param_1[iVar1]) * _DAT_00867604 -
                   _DAT_00867608 * *(float *)(local_24 + iVar1 * 4)) -
                   *(float *)(local_24 + 4 + iVar1 * 4);
        local_18 = (param_1[iVar1 + 1] - param_1[iVar1]) * _DAT_0086760c +
                   *(float *)(local_24 + iVar1 * 4) + *(float *)(local_24 + 4 + iVar1 * 4);
        *(float *)(*param_3 + 0xc + iVar1 * 0x10) =
             (float)iVar1 * ((float)iVar1 * (local_14 - (float)iVar1 * local_18) - local_10) +
             local_c;
        *(float *)(*param_3 + 8 + iVar1 * 0x10) =
             (float)iVar1 * ((float)(iVar1 * 3) * local_18 - _DAT_00867608 * local_14) + local_10;
        *(float *)(*param_3 + 4 + iVar1 * 0x10) = local_14 - (float)(iVar1 * 3) * local_18;
        *(float *)(*param_3 + iVar1 * 0x10) = local_18;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  *in_FS_OFFSET = in_stack_ffffffb0;
  puStack_48 = &LAB_008675fb;
  FUN_008053e8(&local_24,PTR_DAT_008673b8,2);
  return;
}

