// 0085caec FUN_0085caec size=117

void FUN_0085caec(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 extraout_ECX;
  
  if ((*(int *)(param_2 + 0x10) != 0) &&
     (*(int *)(*(int *)(*(int *)(*(int *)(param_4 + -4) + 4) + 0x6c) + 0x2028) != 0)) {
    *(undefined1 *)(*(int *)(param_4 + -4) + 0x54) = 0;
    (**(code **)(**(int **)(*(int *)(*(int *)(*(int *)(param_4 + -4) + 4) + 0x6c) + 0x2028) + 0x4c))
              ();
    if (*(char *)(*(int *)(param_4 + -4) + 0x54) != '\0') {
      FUN_0085ca98(*(int *)(param_4 + -4) + 0x55,param_2,extraout_ECX,param_4);
    }
  }
  return;
}

