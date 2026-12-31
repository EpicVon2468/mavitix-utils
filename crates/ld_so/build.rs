pub fn main() {
	println!("cargo::rustc-link-arg=-nostartfiles");
	println!("cargo::rustc-link-arg=-static-pie");
	println!("cargo::rustc-link-arg=-l:libc.a");
	println!("cargo::rustc-link-arg=-Bno-symbolic");
}
