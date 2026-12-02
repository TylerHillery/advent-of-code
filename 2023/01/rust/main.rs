use std::env;
use std::fs;
use std::path::Path;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let data_dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("2023/01/data");

    let example_input_part_1 = data_dir.join("example_input_part_1.txt");
    let example_input_part_2 = data_dir.join("example_input_part_2.txt");

    println!("I am in {example_input_part_1:?}");
    println!("I am in {example_input_part_2:?}");

    let contents = fs::read_to_string(example_input_part_1)?;
    println!("{contents}");

    Ok(())
}
