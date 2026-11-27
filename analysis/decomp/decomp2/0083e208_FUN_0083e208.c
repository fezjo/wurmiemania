// 0083e208 FUN_0083e208 size=147

bool FUN_0083e208(int *param_1,undefined4 *param_2)

{
  HWND pHVar1;
  HWND pHVar2;
  undefined4 uVar3;
  int iVar4;
  char cVar5;
  int local_1c;
  int local_18;
  int local_14 [2];
  
  pHVar1 = (HWND)FUN_00840888(param_1);
  pHVar2 = GetCapture();
  if (pHVar1 == pHVar2) {
    if ((DAT_008c2bcc == 0) || (param_1 != *(int **)(DAT_008c2bcc + 0x30))) {
      iVar4 = 0;
    }
    else {
      iVar4 = DAT_008c2bcc;
    }
  }
  else {
    cVar5 = '\0';
    FUN_00807668(param_2[2],local_14);
    iVar4 = FUN_0083e174((int)param_1,local_14,0,cVar5);
  }
  if (iVar4 != 0) {
    local_1c = (int)*(short *)(param_2 + 2) - *(int *)(iVar4 + 0x40);
    local_18 = (int)*(short *)((int)param_2 + 10) - *(int *)(iVar4 + 0x44);
    uVar3 = FUN_0080767c((undefined2 *)&local_1c);
    uVar3 = FUN_0083b254(iVar4,*param_2,param_2[1],uVar3);
    param_2[3] = uVar3;
  }
  return iVar4 != 0;
}

