// 0081514c FUN_0081514c size=185

void FUN_0081514c(char *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_138;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  byte local_114 [256];
  char *local_14;
  undefined1 local_d;
  int *local_c;
  undefined4 local_8;
  
  puStack_124 = local_114 + 0x110;
  local_14 = (char *)0x0;
  puStack_128 = &LAB_00815222;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  local_d = 0;
  local_c = param_2;
  local_8 = param_1;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c5824);
  uStackY_138 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_138;
  iVar2 = FUN_00805a68(DAT_008c5820);
  if (-1 < iVar2) {
    iVar2 = iVar2 + 1;
    iVar4 = 0;
    do {
      piVar1 = *(int **)(DAT_008c5820 + iVar4 * 4);
      if ((piVar1 != (int *)0x0) && (piVar1 != DAT_008c2378)) {
        FUN_00803ad4(*piVar1,local_114);
        FUN_00804b98((int *)&local_14,local_114);
        uVar3 = FUN_008089d4(local_14,local_8);
        if ((char)uVar3 != '\0') {
          *local_c = (int)piVar1;
          local_d = 1;
          break;
        }
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStackY_138;
  uStackY_138 = 0x815204;
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c5824);
  return;
}

