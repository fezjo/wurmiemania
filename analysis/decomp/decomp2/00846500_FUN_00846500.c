// 00846500 FUN_00846500 size=254

void FUN_00846500(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if ((char)param_1[0x1a] != '\0') {
    return;
  }
  *(undefined1 *)(param_1 + 0x1a) = 1;
  puStack_1c = &LAB_008465f8;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((char)param_2 != *(char *)((int)param_1 + 0x69)) {
    iVar4 = *(int *)(param_1[0x14] + 8);
    if (-1 < iVar4 + -1) {
      iVar3 = 0;
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      do {
        piVar1 = (int *)FUN_00803d34(*(int **)(*(int *)(param_1[0x14] + 4) + iVar3 * 4),
                                     (int)PTR_PTR_00845c24);
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 0x50))(piVar1,param_2);
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    *(char *)((int)param_1 + 0x69) = (char)param_2;
    if ((0 < param_1[0x1b]) && (*(char *)((int)param_1 + 0x69) != '\0')) {
      iVar4 = FUN_00846058(param_1[0x17]);
      if (-1 < iVar4 + -1) {
        iVar3 = 0;
        do {
          piVar1 = (int *)FUN_00846044(param_1[0x17],iVar3);
          if (piVar1 != param_1) {
            uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00845b1c);
            if (((char)uVar2 != '\0') && (piVar1[0x1b] == param_1[0x1b])) {
              FUN_00846500(piVar1,0);
            }
          }
          iVar3 = iVar3 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    (**(code **)(*param_1 + 0x30))();
  }
  *in_FS_OFFSET = uStack_20;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  return;
}

