// 00805614 FUN_00805614 size=242

void FUN_00805614(BSTR *param_1,int *param_2,char *param_3,int param_4)

{
  int *piVar1;
  char cVar2;
  
  cVar2 = *param_3;
  if (cVar2 == '\n') {
    do {
      FUN_00804988((int *)param_1,(undefined4 *)*param_2);
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else if (cVar2 == '\v') {
    do {
      FUN_0080507c(param_1,(OLECHAR *)*param_2);
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else if (cVar2 == '\f') {
    do {
      FUN_008054e0(param_1);
      param_1 = param_1 + 4;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else if (cVar2 == '\r') {
    piVar1 = (int *)(param_3 + (byte)param_3[1] + 2);
    do {
      FUN_00805614(param_1,param_2,(char *)piVar1[2],piVar1[1]);
      param_1 = (BSTR *)((int)param_1 + *piVar1);
      param_2 = (int *)((int)param_2 + *piVar1);
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else if (cVar2 == '\x0e') {
    do {
      FUN_008054f8((int)param_1,(int)param_2,(int)param_3);
      param_1 = (BSTR *)((int)param_1 + *(int *)(param_3 + (byte)param_3[1] + 2));
      param_2 = (int *)((int)param_2 + *(int *)(param_3 + (byte)param_3[1] + 2));
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else if (cVar2 == '\x0f') {
    do {
      FUN_008062ec((int *)param_1,(int *)*param_2);
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  else {
    if (cVar2 != '\x11') {
      FUN_00802898(CONCAT31((int3)((uint)param_1 >> 8),2));
      return;
    }
    do {
      FUN_00805c64((int *)param_1,*param_2,(int)param_3);
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return;
}

