// Compose paired renders as a stream of 1920 × 1080 BGRA frames.
#import <AppKit/AppKit.h>
#import <CoreText/CoreText.h>
#import <ImageIO/ImageIO.h>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <unistd.h>

constexpr int W = 1920, H = 1080;
constexpr int ivory = 0xfbfaf5, mint = 0x8febd6;
CGContextRef canvas;
CGColorSpaceRef space;

double red(int rgb) { return double(rgb >> 16) / 255; }
double green(int rgb) { return double((rgb >> 8) & 255) / 255; }
double blue(int rgb) { return double(rgb & 255) / 255; }

// Layout coordinates start at the upper left. Quartz draws from the lower left.
void rect(double x, double y, double w, double h, int color, double alpha = 1) {
    CGContextSetRGBFillColor(canvas, red(color), green(color), blue(color), alpha);
    CGContextFillRect(canvas, CGRectMake(x, H - y - h, w, h));
}

double words(NSString *text, double x, double baseline, double size, double weight,
             int color, double align = 0, double opacity = 1, bool mono = false) {
    NSFont *font = mono ? [NSFont monospacedDigitSystemFontOfSize:size weight:weight]
                        : [NSFont systemFontOfSize:size weight:weight];
    NSColor *ink = [NSColor colorWithSRGBRed:red(color) green:green(color)
                                       blue:blue(color) alpha:opacity];
    NSDictionary *attrs = @{NSFontAttributeName: font, NSForegroundColorAttributeName: ink,
                            NSKernAttributeName: @(-size * .013)};
    NSAttributedString *s = [[NSAttributedString alloc] initWithString:text attributes:attrs];
    auto line = CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)s);
    double width = CTLineGetTypographicBounds(line, nullptr, nullptr, nullptr);
    CGContextSetTextMatrix(canvas, CGAffineTransformIdentity);
    CGContextSetTextPosition(canvas, x - width * align, H - baseline);
    CTLineDraw(line, canvas);
    CFRelease(line);
    return width;
}

CGImageRef load(NSString *path) {
    auto source = CGImageSourceCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:path], nullptr);
    if (!source) return nullptr;
    auto image = CGImageSourceCreateImageAtIndex(source, 0, nullptr);
    CFRelease(source);
    return image;
}

void picture(CGImageRef image, double x, double shift) {
    double iw = CGImageGetWidth(image), ih = CGImageGetHeight(image);
    double scale = std::max(960. / iw, 984. / ih);
    CGContextSaveGState(canvas);
    CGContextClipToRect(canvas, CGRectMake(x, 0, 960, 984));
    CGRect bounds = CGRectMake(x + (960 - iw * scale) * .5 + shift * scale,
                               (984 - ih * scale) * .5, iw * scale, ih * scale);
    CGContextDrawImage(canvas, bounds, image);
    CGContextRestoreGState(canvas);
}

bool project(NSDictionary *row, NSString *folder) {
    NSString *base = [folder stringByAppendingPathComponent:row[@"pair"]];
    auto lit = load([base stringByAppendingString:@"-lit.jpg"]);
    auto lines = load([base stringByAppendingString:@"-lines.jpg"]);
    if (!lit || !lines || CGImageGetWidth(lit) != CGImageGetWidth(lines)
            || CGImageGetHeight(lit) != CGImageGetHeight(lines)) {
        fprintf(stderr, "Missing, unreadable or mismatched pair %s\n", base.UTF8String);
        if (lit) CGImageRelease(lit);
        if (lines) CGImageRelease(lines);
        return false;
    }
    rect(0, 0, W, H, 0x040608);
    double t = [row[@"crownPan"] doubleValue];
    double shift = 48 * (t * t * (3 - 2 * t));
    picture(lit, 0, shift);
    picture(lines, 960, shift);
    CGImageRelease(lit);
    CGImageRelease(lines);

    words(@"3D render", 480, 65, 48, .31, ivory, .5);
    words(@"Wireframe", 1440, 65, 48, .31, ivory, .5);
    CGFloat fade[] = {2./255, 4./255, 5./255, .96, 2./255, 4./255, 5./255, 0};
    auto gradient = CGGradientCreateWithColorComponents(space, fade, nullptr, 2);
    CGContextDrawLinearGradient(canvas, gradient, CGPointZero, CGPointMake(0, H - 875),
                                kCGGradientDrawsBeforeStartLocation);
    CGGradientRelease(gradient);

    int build = [row[@"build"] intValue];
    double offset = 44;
    if (build) {
        NSString *number = [NSString stringWithFormat:@"%d / 7", build];
        offset += words(number, 44, 1019, 39, .32, mint, 0, 1, true) + 26;
        for (int i = 1; i <= 7; ++i) {
            double x = 44 + (i - 1) * 99;
            rect(x, 1045, 89, 5, ivory, .38);
            double fill = i < build ? 1 : [row[@"progress"] doubleValue];
            if (i <= build) rect(x, 1045, 89 * fill, 5, mint);
        }
    }
    words(row[@"label"], offset, 1019, 46, .32, ivory);
    words(row[@"measure"], W - 44, 1019, 43, .25, mint, 1, 1, true);
    if ([row[@"osm"] boolValue])
        words(@"© OpenStreetMap contributors", 45, 1054, 22, .12, ivory, 0, .92);
    rect(955, 0, 10, H, 0x010409, .69);
    rect(957, 0, 6, H, 0xf5f6f7);
    return true;
}

int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc != 2 || isatty(fileno(stdout))) {
            fprintf(stderr, "Usage: panels PAIR_DIR < manifest.json > frames.bgra\n");
            return 2;
        }
        NSString *folder = [NSString stringWithUTF8String:argv[1]];
        NSData *data = [[NSFileHandle fileHandleWithStandardInput] readDataToEndOfFile];
        NSArray *rows = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
        if (![rows isKindOfClass:NSArray.class] || !rows.count) {
            fprintf(stderr, "Expected timeline.py --manifest output on stdin\n");
            return 2;
        }
        space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
        std::vector<uint32_t> pixels(W * H);
        auto format = CGBitmapInfo(kCGBitmapByteOrder32Little) | kCGImageAlphaPremultipliedFirst;
        canvas = CGBitmapContextCreate(pixels.data(), W, H, 8, W * 4, space, format);
        if (!canvas) return 1;
        CGContextSetInterpolationQuality(canvas, kCGInterpolationHigh);
        for (NSDictionary *row in rows) {
            @autoreleasepool {
                if (!project(row, folder)) return 1;
                if (fwrite(pixels.data(), 4, pixels.size(), stdout) != pixels.size()) return 1;
            }
        }
        CGContextRelease(canvas);
        CGColorSpaceRelease(space);
        return fflush(stdout) == 0 ? 0 : 1;
    }
}
