"""microCI demonstration videos.

Four scenes, about 60 seconds in total, in a 3Blue1Brown style:
a dark stage, muted ink, a few bright accents, and one story told
in order — intro, lock-in, the way out, sovereignty and security.

Staging rules used throughout:
  * one idea per screen, revealed step by step, never all at once
  * objects move and morph instead of being cleared and redrawn
  * every scene opens with a question or a tension that motivates it
  * the screen stays uncluttered; pauses carry the story

  Intro       -> brand and promise
  Problem     -> Chapter 1: where does the pipeline actually run?
  HowItWorks  -> Chapter 2: what if a pipeline were just text?
  Closing     -> Chapter 3: sovereign CI, then the call to action
"""

from manimlib import *

# 3Blue1Brown-inspired palette: dark stage, muted ink, few bright accents.
INK = GREY_A        # main text
MUTED = GREY_B      # secondary text
ACCENT = BLUE       # microCI itself
WARN = RED          # lock-in, never used for microCI
YAML_COLOR = YELLOW
BASH_COLOR = GREEN


def caption_line(text, color=INK):
    """Bottom-band caption, same position in every scene."""
    return Text(text, font_size=28, color=color).to_edge(DOWN, buff=0.8)


class Intro(Scene):
    """Blue title card: the brand in two sentences (about 11 seconds)."""

    def construct(self):
        title = Text("microCI", font_size=80, color=ACCENT)
        tagline = Text("Write your pipeline once.  Run it anywhere.", font_size=30, color=INK)
        tagline.next_to(title, DOWN, buff=0.5)

        self.play(Write(title), run_time=1.5)
        self.play(FadeIn(tagline, shift=UP * 0.3), run_time=1.0)
        self.wait(7.5)
        self.play(FadeOut(VGroup(title, tagline)), run_time=0.8)
        self.wait(0.2)


class Problem(Scene):
    """Chapter 1: the pipeline drifts into a vendor's cloud (about 17 seconds)."""

    def construct(self):
        # Honest framing: a question the audience already feels.
        question = Text("Where does your pipeline actually run?", font_size=34, color=INK)
        question.to_edge(UP, buff=0.9)

        pipeline = Text("your pipeline", font_size=30, color=INK)
        items = VGroup(
            *[Text(item, font_size=24, color=MUTED) for item in ("code", "secrets", "artifacts")]
        ).arrange(DOWN, buff=0.2).next_to(pipeline, DOWN, buff=0.35)
        stage = VGroup(pipeline, items).arrange(DOWN)
        stage.move_to(LEFT * 3.6 + DOWN * 0.5)

        cloud = RoundedRectangle(
            corner_radius=0.45, width=3.2, height=2.1, color=MUTED, stroke_width=2
        ).move_to(RIGHT * 3.4 + DOWN * 0.5)
        cloud_label = Text("vendor CI", font_size=26, color=MUTED).move_to(cloud)

        caption = caption_line("Your code, on someone else's servers.", WARN)

        self.play(Write(question), run_time=1.2)
        self.wait(1.2)
        self.play(FadeIn(stage[0]), LaggedStart(*[FadeIn(item, shift=RIGHT * 0.3) for item in items], lag_ratio=0.3))
        self.wait(1)
        self.play(ShowCreation(cloud), Write(cloud_label))
        self.wait(1)
        # The same mobjects migrate into the cloud; nothing is redrawn.
        self.play(
            *[
                item.animate.move_to(cloud.get_center() + DOWN * 0.2).scale(0.75)
                for item in items
            ],
            stage[0].animate.move_to(cloud.get_center() + UP * 1.6).set_color(MUTED),
            run_time=1.8,
        )
        self.play(cloud.animate.set_color(WARN), run_time=0.6)
        self.play(FadeIn(caption, shift=UP * 0.3))
        self.wait(3.5)
        self.play(FadeOut(VGroup(question, stage, cloud, cloud_label, caption)), run_time=0.8)
        self.wait(0.2)


class HowItWorks(Scene):
    """Chapter 2: what if a pipeline were just text? (about 18 seconds)."""

    def construct(self):
        question = Text("What if a pipeline were just text?", font_size=34, color=INK)
        question.to_edge(UP, buff=0.9)

        # A pipeline is YAML: small, declarative, readable.
        yaml_lines = VGroup(
            Text("pipeline.yml", font_size=28, color=YAML_COLOR),
            Text("steps:", font_size=26, color=INK),
            Text("  - build", font_size=26, color=MUTED),
            Text("  - test", font_size=26, color=MUTED),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.18)
        yaml_box = SurroundingRectangle(yaml_lines, color=YAML_COLOR, buff=0.3)
        yaml_block = VGroup(yaml_box, yaml_lines).move_to(LEFT * 3.2 + DOWN * 0.4)

        # microCI turns that text into a plain Bash script — a morph, not a redraw.
        bash_lines = VGroup(
            Text("build.sh", font_size=28, color=BASH_COLOR),
            Text("# auditable plain bash", font_size=24, color=MUTED),
            Text("./build && ./test", font_size=26, color=INK),
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.18)
        bash_box = SurroundingRectangle(bash_lines, color=BASH_COLOR, buff=0.3)
        bash_block = VGroup(bash_box, bash_lines).move_to(RIGHT * 3.2 + DOWN * 0.4)

        tool = Text("microCI", font_size=30, color=ACCENT)
        arrow = Arrow(yaml_block.get_right(), bash_block.get_left(), buff=0.5, color=INK)
        tool.next_to(arrow, UP, buff=0.3)

        where = VGroup(
            *[Text(place, font_size=26, color=ACCENT) for place in ("your laptop", "your CI", "an air-gapped server")]
        ).arrange(RIGHT, buff=1.2).to_edge(DOWN, buff=1.6)

        self.play(Write(question), run_time=1.2)
        self.wait(1)
        self.play(ShowCreation(yaml_box), FadeIn(yaml_lines, shift=UP * 0.3))
        self.wait(1.5)
        self.play(GrowArrow(arrow), Write(tool))
        self.wait(1)
        # Morph the YAML block into the Bash block, line by line.
        self.play(ReplacementTransform(yaml_box, bash_box))
        self.play(
            ReplacementTransform(yaml_lines[0], bash_lines[0]),
            ReplacementTransform(yaml_lines[1], bash_lines[1]),
            ReplacementTransform(yaml_lines[2], bash_lines[2]),
            FadeOut(yaml_lines[3]),
            run_time=1.5,
        )
        self.wait(1.5)
        self.play(LaggedStart(*[FadeIn(place, shift=UP * 0.3) for place in where], lag_ratio=0.4))
        self.wait(3)
        self.play(FadeOut(VGroup(question, yaml_block, bash_block, tool, arrow, where)), run_time=0.8)
        self.wait(0.2)


class Closing(Scene):
    """Chapter 3: sovereignty and security, then the call to action (about 16 seconds)."""

    def construct(self):
        title = Text("Sovereign CI", font_size=52, color=INK)

        # Revealed one promise at a time; the screen never fills up.
        promises = VGroup(
            *[Text(promise, font_size=30, color=MUTED) for promise in (
                "Your infrastructure runs it",
                "Your code never leaves your hands",
                "Every step is auditable plain bash",
                "Air-gapped environments welcome",
            )]
        ).arrange(DOWN, aligned_edge=LEFT, buff=0.4)
        dots = VGroup(*[Dot(radius=0.07, color=ACCENT) for _ in promises])
        for dot, promise in zip(dots, promises):
            dot.next_to(promise, LEFT, buff=0.4)
        title.next_to(promises[0], UP, buff=1.1)

        command = Text("microCI | bash", font_size=30, color=BASH_COLOR)
        command_box = SurroundingRectangle(command, buff=0.28, color=BASH_COLOR)
        command_group = VGroup(command_box, command).move_to(DOWN * 2.4)

        tagline = Text("Write your pipeline once.  Run it anywhere.", font_size=26, color=ACCENT)
        tagline.next_to(command_group, DOWN, buff=0.5)

        self.play(Write(title))
        self.wait(0.8)
        for promise, dot in zip(promises, dots):
            self.play(FadeIn(promise, shift=RIGHT * 0.3), FadeIn(dot))
            self.wait(0.45)
        self.wait(1.2)
        self.play(ShowCreation(command_box), Write(command))
        self.play(FadeIn(tagline))
        self.wait(4.5)