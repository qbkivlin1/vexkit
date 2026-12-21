// template type list.
let single_type_list = [
    'int64',
    'double',
    'FString',
    'FVector2D',
    'FVector',
    'FVector4',
    'FVC_Mat2',
    'FVC_Mat3',
    'FMatrix',
    'FVC_Dict',
    // 'FVC_Void'
];
let array_type_list = single_type_list.map(v => `TArray<${v}>`)
let type_list = single_type_list.concat(array_type_list);

// template shortcut list.
let single_shortcut_list = [
    'I',
    'F',
    'S',
    'U',
    'V',
    'P',
    '2',
    '3',
    '4',
    'D',
    // '0'
];
let array_shortcut_list = single_shortcut_list.map(v => `T${v}`)
let shortcut_list = single_shortcut_list.concat(array_shortcut_list);

let type_count = type_list.length;
let single_type_count = single_type_list.length;

for(let i = 0; i < single_type_count; i++)
{
    let single_shortcut = single_shortcut_list[i];
    let array_shortcut = array_shortcut_list[i];
    let single_type = single_type_list[i];
    let array_type = array_type_list[i];

    let arg_count = 10;
    let single_shortcut_union = ''
    let signature_union = ''
    let function_body = ''
    let stmt_body = ''
    for(let j = 0; j < arg_count; j++)
    {
        single_shortcut_union += `${single_shortcut}`
        signature_union += `UPARAM(ref) ${single_type}& Op${j}, `
        stmt_body += `Result.Add(Op${j});`
        function_body +=`
        UFUNCTION(BlueprintCallable, Category="VexKit")
        static void Array_${array_shortcut}${single_shortcut_union}(UPARAM(ref) ${array_type}& Result, ${signature_union} UPARAM(ref) FVC_VexContextInstance& VexContext);
        {
            ${stmt_body}
        }
        `
    }

    console.log(function_body);
}




