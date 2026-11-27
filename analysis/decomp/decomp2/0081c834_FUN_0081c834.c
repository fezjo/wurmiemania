// 0081c834 FUN_0081c834 size=166

void FUN_0081c834(int param_1,char *param_2)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  char *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (char *)0x0;
  puStack_20 = &LAB_0081c8da;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = 0;
  if (param_2 != (char *)0x0) {
    while (pcVar3 = param_2, *param_2 != '\0') {
      for (; (*pcVar3 != '\0' && (1 < (byte)(*pcVar3 - 0x2dU))); pcVar3 = pcVar3 + 1) {
      }
      FUN_00804a24((int *)&local_c,(undefined4 *)param_2,(int)pcVar3 - (int)param_2);
      iVar1 = FUN_00821f94(param_1,local_c);
      if ((iVar1 == 0) && (uVar2 = FUN_008089d4(local_c,"Owner"), (char)uVar2 != '\0')) {
        iVar1 = param_1;
      }
      if (iVar1 == 0) goto LAB_0081c8c4;
      param_2 = pcVar3;
      if (*pcVar3 == '.') {
        param_2 = pcVar3 + 1;
      }
      if (*param_2 == '-') {
        param_2 = param_2 + 1;
      }
      if (*param_2 == '>') {
        param_2 = param_2 + 1;
      }
      param_1 = iVar1;
    }
    local_8 = param_1;
  }
LAB_0081c8c4:
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0081c8e1;
  puStack_20 = (undefined1 *)0x81c8d9;
  FUN_00804934((int *)&local_c);
  return;
}

