# Project Structure

This codebase is organized according to the different phases of the project. As discussed, the project will be handled in two phases:

1. **Compilation Phase**
2. **Machine Learning Phase**

## Repository Structure

The current repository structure is:

```text
optimind/
├── index.html
├── readme.md
│
├── compilation_track/
│   ├── readme.md
│   └── test/
│
└── docs/
    └── synopsis/
```

## Project Phases

### 1. Compilation Phase

The Compilation Phase contains all the work related to the compilation track.

For more details, refer to the Compilation Track README.

### 2. Machine Learning Phase

The Machine Learning Phase will be taken up after the completion of the Compilation Phase.

The corresponding structure and documentation will be added as the project progresses.

## Documentation

All project-related documentation is maintained inside the `docs` directory.

Each event or activity will have its own dedicated directory containing all the relevant documents.

For example:

- Synopsis Documentation

As more events are introduced, their documentation will be organized similarly:

```text
docs/
├── synopsis/
├── <event-name>/
└── ...
```

## Contributing

It is highly recommended that you **fork the repository, clone it locally, and contribute using Git and GitHub**.

If you are new to Git or GitHub, this project is also an opportunity to learn and practice them while contributing to the codebase.

### Recommended Workflow

#### 1. Fork the Repository

Fork this repository to your GitHub account.

#### 2. Clone Your Fork

Clone your fork to your local machine:

```bash
git clone <your-fork-url>
```

Then move into the project directory:

```bash
cd optimind
```

#### 3. Create a Branch

Create a separate branch for your work:

```bash
git checkout -b <branch-name>
```

For example:

```bash
git checkout -b add-synopsis-documentation
```

#### 4. Make Your Changes

Make the required changes to the project.

You can check the changes using:

```bash
git status
```

#### 5. Stage Your Changes

Once you are satisfied with your changes:

```bash
git add .
```

#### 6. Commit Your Changes

Create a meaningful commit:

```bash
git commit -m "Add synopsis documentation"
```

#### 7. Push Your Branch

Push the branch to your GitHub fork:

```bash
git push origin <branch-name>
```

For example:

```bash
git push origin add-synopsis-documentation
```

#### 8. Create a Pull Request

After pushing your branch, open the repository on GitHub and create a **Pull Request** from your branch to the main repository.

## Learning Git and GitHub

You are encouraged to learn Git and GitHub **while working on the project**.

You do not need to master Git and GitHub beforehand. The recommended approach is to learn the basics and gradually become comfortable with the workflow through actual contributions.

Useful resources:

- Git Documentation
- GitHub Documentation
- GitHub Getting Started Guide

> **Note:** Please use Git and GitHub for your contributions instead of directly modifying the main repository. This keeps the project organized and allows everyone to review changes through Pull Requests.